#pragma once

#include <unordered_set>

class UI;
class UIElement;
class UIWindow;
class UIPopUp;
class UIText;
class UIInput;
class UILogic;

class UIRenderer
{
public:

    explicit UIRenderer(UILogic& logic);

    void DrawAll(UI& ui);

private:

    // Dispatches by element kind: window, popup or plain widget.
    // Returns true if a widget was clicked.
    bool DrawNode(
        UI& ui,
        UIElement& element
    );

    // The same for every container (window, popup).
    // Returns true if any child widget was clicked.
    bool DrawChildren(
        UI& ui,
        const UIElement& parent
    );

    void DrawWindow(
        UI& ui,
        UIWindow& window
    );

    // A window placed inside another window or popup.
    void DrawChildWindow(
        UI& ui,
        UIWindow& window
    );

    void DrawPopUp(
        UI& ui,
        UIPopUp& popup
    );

    // Returns true if the widget was clicked.
    bool DrawWidget(
        UIElement& element
    );

    void DrawTextElement(
        UIText& text
    );

    void DrawInput(
        UIInput& input
    );

private:

    UILogic& m_Logic;

    // IDs of the popups that were opened in ImGui.
    std::unordered_set<int> m_OpenedPopups;
};
