
#pragma once

#include <string>
#include <unordered_set>

class UI;
class UIElement;
class UIWindow;
class UIPopUp;
class UILogic;

class UIRenderer
{
public:

    explicit UIRenderer(UILogic& logic);

    void DrawAll(UI& ui);

private:

    void DrawWindow(
        UI& ui,
        UIWindow& window
    );

    void DrawElement(
        UIElement& element
    );

    void DrawPopUp(
        UIPopUp& popup
    );

private:

    UILogic& m_Logic;

    std::unordered_set<std::string> m_OpenedPopups;
};
