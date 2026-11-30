#pragma once

#include "../UIElement.h"

#include <imgui.h>

class UIWindow : public UIElement
{
public:

    UIWindow() = default;

    ~UIWindow() override = default;

public:

    const char* GetType() const override;

    ImGuiWindowFlags getWindowFlags() const;

    void setWindowFlags(
        ImGuiWindowFlags flags
    );

private:

    ImGuiWindowFlags WindowFlags = 0;
};