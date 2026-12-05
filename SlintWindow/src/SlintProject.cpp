#include "SlintProject.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

SlintProject::SlintProject() : ui_(SakuraProject::ProjectWindow::create())
{
    BindEvents();
}

void SlintProject::show()
{
    ui_->window().show();
}

void SlintProject::close()
{
    ui_->window().hide();
}

void SlintProject::SetProjectData(const ProjectData &data)
{
    ui_->set_project_name(data.name);
    ui_->set_dirty(data.dirty);
    ui_->set_selected(data.selected);
    ui_->set_steps(std::make_shared<slint::VectorModel<Step>>(data.steps));
}

void SlintProject::SetSaveHandler(ProjectHandler handler)
{
    save_handler_ = std::move(handler);
}

void SlintProject::SetApplyHandler(ProjectHandler handler)
{
    apply_handler_ = std::move(handler);
}

SlintProject::ProjectData SlintProject::GetProjectData() const
{
    ProjectData data;
    data.name = ui_->get_project_name();
    data.dirty = ui_->get_dirty();
    data.selected = ui_->get_selected();

    const auto model = ui_->get_steps();
    if (model) {
        data.steps.reserve(model->row_count());
        for (size_t i = 0; i < model->row_count(); ++i) {
            if (auto step = model->row_data(i))
                data.steps.push_back(*step);
        }
    }
    return data;
}

void SlintProject::BindEvents()
{
    ui_->window().on_close_requested([] {
        // 工程页单独关闭时只隐藏它，不结束主窗口事件循环。
        return slint::CloseRequestResponse::HideWindow;
    });

    ui_->on_new_project([this] {
        ProjectData data;
        data.name = "New Project";
        SetProjectData(data);
        std::cout << "[Project] created a new empty project" << std::endl;
    });

    ui_->on_import_project([this] {
        // 用示例数据演示导入方向：后端读取文件后调用 SetProjectData 更新界面。
        ProjectData imported;
        imported.name = "Imported Demo";
        imported.steps = {
            Step{0, "Imported Temperature", 2, 0, "0x0100", "1", 1, "°C", "0.1", "0", "", "", ""},
            Step{2, "Delay 750 ms", 2, 0, "", "", 0, "", "1", "0", "", "", "750"},
        };
        SetProjectData(imported);
        std::cout << "[Project] imported project data into the UI" << std::endl;
    });

    ui_->on_save_project([this] {
        const auto data = GetProjectData();
        std::cout << "[Project] save requested: " << data.name
                  << ", steps=" << data.steps.size() << std::endl;
        if (save_handler_)
            save_handler_(data); // 在这里序列化并生成工程文件。
        ui_->set_dirty(false);   // Save 回调成功返回后清除未保存标记。
    });

    ui_->on_apply_project([this] {
        const auto data = GetProjectData();
        if (apply_handler_)
            apply_handler_(data);
    });

    ui_->on_new_step([this] {
        auto data = GetProjectData();
        data.steps.push_back(Step{0, "New Register", 2, 0, "0x0000", "1", 2, "", "1", "0", "", "", ""});
        data.selected = static_cast<int>(data.steps.size()) - 1;
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_add_file_step([this] {
        auto data = GetProjectData();
        data.steps.push_back(Step{1, "File Download", 2, 1, "0x1000", "", 0, "", "1", "0", "", "240", ""});
        data.selected = static_cast<int>(data.steps.size()) - 1;
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_add_delay([this](const slint::SharedString &milliseconds) {
        auto data = GetProjectData();
        const auto text = std::string(std::string_view(milliseconds));
        data.steps.push_back(Step{2, slint::SharedString("Delay " + text + " ms"), 2, 0, "", "", 0, "", "1", "0", "", "", milliseconds});
        data.selected = static_cast<int>(data.steps.size()) - 1;
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_move_up([this](int index) {
        auto data = GetProjectData();
        if (index <= 0 || static_cast<size_t>(index) >= data.steps.size())
            return;
        std::swap(data.steps[static_cast<size_t>(index)], data.steps[static_cast<size_t>(index - 1)]);
        data.selected = index - 1;
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_move_down([this](int index) {
        auto data = GetProjectData();
        if (index < 0 || static_cast<size_t>(index + 1) >= data.steps.size())
            return;
        std::swap(data.steps[static_cast<size_t>(index)], data.steps[static_cast<size_t>(index + 1)]);
        data.selected = index + 1;
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_delete_step([this](int index) {
        auto data = GetProjectData();
        if (index < 0 || static_cast<size_t>(index) >= data.steps.size())
            return;
        data.steps.erase(data.steps.begin() + index);
        data.selected = data.steps.empty() ? 0 : std::min(index, static_cast<int>(data.steps.size()) - 1);
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_clear_steps([this] {
        auto data = GetProjectData();
        data.steps.clear();
        data.selected = 0;
        data.dirty = true;
        SetProjectData(data);
    });

    ui_->on_browse_file([this](int index) {
        auto data = GetProjectData();
        if (index < 0 || static_cast<size_t>(index) >= data.steps.size())
            return;
        data.steps[static_cast<size_t>(index)].file_name = "recipe_demo.csv";
        SetProjectData(data);
    });
}
