#pragma once

#include "../UIElement.h"

#include <imgui.h>

class UIPopUp : public UIElement
{
public:
    UIPopUp() = default;

    ~UIPopUp() override = default;

    const char* GetType() const override;

private:

};
