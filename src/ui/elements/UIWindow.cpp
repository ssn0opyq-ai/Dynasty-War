#include "UIWindow.h"

const char* UIWindow::GetType() const
{
    return "Window";
}

ImGuiWindowFlags
UIWindow::getWindowFlags() const
{
    return WindowFlags;
}

void UIWindow::setWindowFlags(
    ImGuiWindowFlags flags)
{
    WindowFlags = flags;
}