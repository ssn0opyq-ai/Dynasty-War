#pragma once

#include "UI.h"
#include "../core/DataManager.h"

class UIRenderer
{
public:

    UIRenderer(DataManager& dm);

    void DrawAll(UI& ui);

    void HandleButton(UIElement& element);

private:

    void DrawWindow(
        UI& ui,
        UIWindow& window
    );

    void DrawElement(
        UIElement& element,
        UI& ui
    );

    void DrawPopUp(UIElement& element);

    DataManager& DM;
};