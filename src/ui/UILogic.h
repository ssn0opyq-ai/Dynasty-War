#pragma once

class DataManager;
class CommandQueue;
class CommandExecutor;
class UI;
class UIElement;
class UIPopUp;
class UIInput;
class UIText;

class UILogic
{
public:

    UILogic(
        DataManager& dm,
        CommandQueue& queue,
        CommandExecutor& executor
    );

    // A click only queues the button's actions as commands.
    void HandleButton(UIElement& element);

    // The typed text goes to the command queue as a command line and
    // the input is cleared. Returns false if there was nothing to send.
    bool SubmitInput(UIInput& input);

    // Refreshes a text bound to commands: runs them as read-only queries
    // (at most once per refresh interval) and shows their output.
    // 'now' is the time in seconds.
    void UpdateText(UIText& text, double now);

    bool IsPopupRequested(const UIPopUp& popup);

    bool IsOpenRequested(const UIElement& element);

    void ClosePopup(const UIPopUp& popup);

    // Opens or closes an element through its open bind,
    // or through its own Open flag if it has no bind.
    bool SetOpen(UIElement& element, bool open);

    // Startup check: every open bind must point to an existing
    // boolean State. Problems are logged, returns false if any.
    bool ValidateBinds(const UI& ui);

private:

    DataManager& DM;

    CommandQueue& m_Queue;

    CommandExecutor& m_Executor;
};
