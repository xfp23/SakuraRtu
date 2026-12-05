/**
 * @file SlintWindow.h
 * @author xfp23
 * @brief 
 * @version 0.1
 * @date 2026-04-15
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once
#include "Global.h"
#include "main.h"
#include "SlintProject.h"

#include <string>
#include <vector>

class SlintWindow
{
private:
    slint::ComponentHandle<AppWindow> ui_;
    SlintProject project_window_;

    int ch = 0;

    void WindowClick_Close();
    void BtnClick_AddCounter();
    void BindEvents();
public:
    SlintWindow();
    ~SlintWindow();

    void show();

    // UI -> Backend: obtain the checked register rows for a read operation.
    std::vector<RegRow> GetSelectedRegisters() const;

    // Backend -> UI: replace the displayed register rows after loading / polling.
    void SetRegisterRows(const std::vector<RegRow> &rows);
};
