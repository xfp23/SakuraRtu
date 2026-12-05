#include "SlintWindow.h"

#include <algorithm>
#include <charconv>
#include <iomanip>
#include <sstream>
#include <string_view>

namespace
{
std::string ToStdString(const slint::SharedString &value)
{
    return std::string(std::string_view(value));
}

size_t GetRegisterCount(const slint::SharedString &value)
{
    const auto text = ToStdString(value);
    unsigned long parsed = 0;
    const auto result = std::from_chars(text.data(), text.data() + text.size(), parsed, 10);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size() || parsed == 0)
        return 1;
    return static_cast<size_t>(std::min(parsed, 65536UL));
}

slint::SharedString AddressAtOffset(const slint::SharedString &address, size_t offset)
{
    const std::string text = ToStdString(address);
    const bool hex = text.size() > 2 && text[0] == '0' && (text[1] == 'x' || text[1] == 'X');
    const size_t prefix = hex ? 2 : 0;
    const auto digits = std::string_view(text).substr(prefix);
    unsigned long start = 0;
    const auto result = std::from_chars(digits.data(), digits.data() + digits.size(), start, hex ? 16 : 10);
    if (digits.empty() || result.ec != std::errc{} || result.ptr != digits.data() + digits.size())
        return address;

    const size_t width = digits.size();
    std::ostringstream formatted;
    if (hex)
        formatted << text.substr(0, 2) << std::uppercase << std::hex;
    else
        formatted << std::dec;
    formatted << std::setfill('0') << std::setw(static_cast<int>(width)) << (start + offset);
    return slint::SharedString(formatted.str());
}
}

using namespace std;

SlintWindow::SlintWindow() : ui_(AppWindow::create())
{
    this->BindEvents();
}

SlintWindow::~SlintWindow()
{

}

/**
 * @brief 绑定事件，用户根据自己UI按照lambda的方式去回调自创建的事件
 * 
 */
void SlintWindow::BindEvents()
{
    project_window_.SetSaveHandler([](const SlintProject::ProjectData &data) {
        cout << "[Project] backend received " << data.steps.size()
             << " steps to serialize to the project file" << endl;
    });
    project_window_.SetApplyHandler([this](const SlintProject::ProjectData &data) {
        std::vector<RegRow> register_rows;
        register_rows.reserve(data.steps.size());

        for (const auto &step : data.steps) {
            // Delay 步骤属于流程控制，不显示在首页寄存器表中。
            if (step.kind == 2)
                continue;

            const size_t count = step.kind == 0 ? GetRegisterCount(step.count) : 1;
            for (size_t offset = 0; offset < count; ++offset) {
                RegRow row{};
                row.name = count == 1 ? step.desc
                    : slint::SharedString(ToStdString(step.desc) + " [" + std::to_string(offset + 1) + "]");
                row.addr = step.kind == 1 ? slint::SharedString("—") : AddressAtOffset(step.address, offset);
                row.unit = step.unit;
                row.factor = step.factor;
                row.offset = step.offset;
                row.writable = step.kind == 0 && step.op == 1;
                row.file_download = step.kind == 1;
                row.ok = false;
                row.error_message = "Not read yet";
                row.comment = data.name;
                row.flag = false;
                row.ver = 0;

                if (step.kind == 1) {
                    row.func = "File Download";
                    row.dtype = "FILE";
                    row.value = step.file_name;
                } else {
                    switch (step.reg_type) {
                    case 0:
                        row.func = step.op == 1
                            ? (count > 1 ? "15 Write Multiple Coils" : "05 Write Coil")
                            : "01 Read Coils";
                        break;
                    case 1: row.func = "02 Read Discrete Inputs"; break;
                    case 2:
                        row.func = step.op == 1
                            ? (count > 1 ? "16 Write Multiple Registers" : "06 Write Register")
                            : "03 Read Holding";
                        break;
                    case 3: row.func = "04 Read Input"; break;
                    default: row.func = "Unknown"; break;
                    }

                    switch (step.dtype) {
                    case 0: row.dtype = "BOOL"; break;
                    case 1: row.dtype = "INT16"; break;
                    case 2: row.dtype = "UINT16"; break;
                    case 3: row.dtype = "INT32"; break;
                    case 4: row.dtype = "UINT32"; break;
                    case 5: row.dtype = "FLOAT32"; break;
                    default: row.dtype = "Unknown"; break;
                    }
                    row.value = "—"; // 串口读取后再用 SetRegisterRows() 回填实际值。
                }
                register_rows.push_back(std::move(row));
            }
        }

        SetRegisterRows(register_rows);
        ui_->set_search_text("");
        ui_->set_search_active(false);
        ui_->set_sel_base(false);
        ui_->set_sel_epoch(ui_->get_sel_epoch() + 1);
        cout << "[Project] applied " << data.name << ": sent "
             << register_rows.size() << " register rows to AppWindow" << endl;
    });

    ui_->on_goto_project([this] { project_window_.show(); });
    ui_->on_search_registers([](const slint::SharedString &text, int mode) {
        cout << "[AppWindow] search text=" << text << ", mode=" << mode << endl;
    });
    ui_->on_read_once([this] {
        const auto selected = GetSelectedRegisters();
        cout << "[AppWindow] read once, connected=" << ui_->get_connected()
             << ", link=" << ui_->get_link_info()
             << ", selected registers=" << selected.size() << endl;
        for (const auto &row : selected)
            cout << "  read " << row.name << " @ " << row.addr
                 << " type=" << row.dtype << endl;
        // 真实串口读取完成后，把更新后的整组 rows 交给 SetRegisterRows()。
    });
    ui_->on_write_value([](const slint::SharedString &name, const slint::SharedString &value) {
        cout << "[AppWindow] write name=" << name << ", value=" << value << endl;
    });
    ui_->on_toggle_poll([this] {
        cout << "[AppWindow] polling=" << ui_->get_polling() << endl;
    });

    ui_->window().on_close_requested([this]()
                                     {
        
        WindowClick_Close();
        // 返回 CloseRequestResponse::HideWindow 以允许关闭（隐藏）
        // 返回 CloseRequestResponse::KeepWindow 可拦截并阻止关闭
        return slint::CloseRequestResponse::HideWindow; });
}

/**
 * @brief 显示
 * 
 */
void SlintWindow::show()
{
    this->ui_->run();
}

/**
 * @brief 窗口关闭回调
 * 
 */
void SlintWindow::WindowClick_Close()
{
    // 首页是应用主窗口:关闭工程页并结束 Slint 事件循环。
    project_window_.close();
    slint::quit_event_loop();
}

std::vector<RegRow> SlintWindow::GetSelectedRegisters() const
{
    std::vector<RegRow> selected;
    const auto rows = ui_->get_registers();
    if (!rows)
        return selected;

    const int epoch = ui_->get_sel_epoch();
    const bool default_selected = ui_->get_sel_base();
    selected.reserve(rows->row_count());
    for (size_t i = 0; i < rows->row_count(); ++i) {
        const auto row = rows->row_data(i);
        if (row && (row->ver == epoch ? row->flag : default_selected))
            selected.push_back(*row);
    }
    return selected;
}

void SlintWindow::SetRegisterRows(const std::vector<RegRow> &rows)
{
    ui_->set_registers(std::make_shared<slint::VectorModel<RegRow>>(rows));
}

void SlintWindow::BtnClick_AddCounter()
{

}

