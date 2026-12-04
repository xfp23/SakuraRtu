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

class SlintWindow
{
private:
    slint::ComponentHandle<AppWindow> ui_;

    int ch = 0;

    void WindowClick_Close();
    void BtnClick_AddCounter();
    void BindEvents();
public:
    SlintWindow();
    ~SlintWindow();

    void show();
};
