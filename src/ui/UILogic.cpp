#include "UILogic.h"

#include <algorithm>
#include <cctype>
#include <string>

#include "../core/DataManager.h"
#include "../command system/CommandQueue.h"
#include "../command system/CommandExecutor.h"

#include "UI.h"
#include "UIElement.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"
#include "elements/UIInput.h"
#include "elements/UIText.h"

#include <spdlog/spdlog.h>


UILogic::UILogic(
    DataManager& dm,
    CommandQueue& queue,
    CommandExecutor& executor)
    : DM(dm)
    , m_Queue(queue)
    , m_Executor(executor)
{
}


void UILogic::HandleButton(UIElement& element)
{
    UIButton* button =
        dynamic_cast<UIButton*>(&element);

    if (!button)
        return;

    const auto& actions = button->getActionList();

    spdlog::info(
        "Button '{}' clicked, {} action(s) queued",
        button->getName(),
        actions.size()
    );

    for (const auto& action : actions)
        m_Queue.Push(action);
}


bool UILogic::SubmitInput(UIInput& input)
{
    std::string& text = input.GetText();

    const bool blank = std::all_of(
        text.begin(),
        text.end(),
        [](unsigned char c)
        {
            return std::isspace(c) != 0;
        }
    );

    if (blank)
    {
        input.ClearText();
        return false;
    }

    m_Queue.Push(text);

    input.ClearText();

    return true;
}


void UILogic::UpdateText(UIText& text, double now)
{
    if (!text.NeedsRefresh(now))
        return;

    text.MarkRefreshed(now);

    std::string output;

    bool first = true;

    for (const auto& bind : text.GetBinds())
    {
        // Only read-only commands: a text must never change anything.
        const CommandResult result = m_Executor.Query(bind);

        if (!first)
            output += '\n';

        first = false;

        output += result.Message;
    }

    text.SetBoundText(output);
}


bool UILogic::IsPopupRequested(const UIPopUp& popup)
{
    const auto& bind = popup.getOpenBind();

    // Binds are checked once at startup (ValidateBinds),
    // so no logging here: this runs every frame.
    if (bind.empty() || !DM.GetStateManager().HaveState(bind))
        return false;

    const auto& state =
        DM.GetStateManager().GetState(bind);

    return state.is_boolean() && state.get<bool>();
}


bool UILogic::IsOpenRequested(const UIElement& element)
{
    const auto& bind = element.getOpenBind();

    if (bind.empty())
        return element.isOpen();

    if (!DM.GetStateManager().HaveState(bind))
        return false;

    const auto& state =
        DM.GetStateManager().GetState(bind);

    return state.is_boolean() && state.get<bool>();
}


void UILogic::ClosePopup(const UIPopUp& popup)
{
    const auto& bind = popup.getOpenBind();

    // An empty path would address the whole State tree.
    if (bind.empty())
        return;

    DM.GetStateManager().SetState(
        bind,
        false
    );
}


bool UILogic::SetOpen(
    UIElement& element,
    bool open)
{
    const auto& bind = element.getOpenBind();

    if (bind.empty())
    {
        element.setOpen(open);
        return true;
    }

    auto& states = DM.GetStateManager();

    if (!states.HaveState(bind) ||
        !states.GetState(bind).is_boolean())
    {
        spdlog::error(
            "Open bind of '{}' is not a boolean State: {}",
            element.getName(),
            bind
        );

        return false;
    }

    return states.SetState(bind, open);
}


bool UILogic::ValidateBinds(const UI& ui)
{
    bool valid = true;

    for (const auto& element : ui.GetElements())
    {
        const auto& bind = element->getOpenBind();

        if (bind.empty())
            continue;

        auto& states = DM.GetStateManager();

        if (!states.HaveState(bind))
        {
            spdlog::error(
                "'{}' (id {}): open bind State not found: {}",
                element->getName(),
                element->getID(),
                bind
            );

            valid = false;
        }
        else if (!states.GetState(bind).is_boolean())
        {
            spdlog::error(
                "'{}' (id {}): open bind State is not boolean: {}",
                element->getName(),
                element->getID(),
                bind
            );

            valid = false;
        }
    }

    return valid;
}
