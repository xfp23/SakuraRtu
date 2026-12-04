#include "SlintWindow.h"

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

    // ui_->on_request_increase_value([this](){  });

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

}

void SlintWindow::BtnClick_AddCounter()
{

}

