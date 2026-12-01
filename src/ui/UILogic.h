
#pragma once

class DataManager;
class UIElement;
class UIPopUp;

class UILogic
{
public:

    explicit UILogic(DataManager& dm);

    void HandleButton(UIElement& element);

    bool IsPopupRequested(const UIPopUp& popup);

    void ClosePopup(const UIPopUp& popup);

private:

    DataManager& DM;
};
