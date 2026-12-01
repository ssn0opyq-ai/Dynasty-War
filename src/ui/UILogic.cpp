
#include "UILogic.h"

#include "../core/DataManager.h"

#include "UIElement.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"

#include <spdlog/spdlog.h>


UILogic::UILogic(DataManager& dm)
    : DM(dm)
{
}


void UILogic::HandleButton(UIElement& element)
{
    UIButton* button =
        dynamic_cast<UIButton*>(&element);

    if (!button)
        return;

    for (const auto& action : button->getActionList())
    {
        try
        {
            const auto& oldState =
                DM.GetStateManager().GetState(action);

            if (!oldState.is_boolean())
            {
                spdlog::error(
                    "Action state is not boolean: {}",
                    action
                );

                continue;
            }

            const bool before = oldState.get<bool>();

            DM.GetStateManager().SwitchState(action);

            const bool after =
                DM.GetStateManager().GetState(action).get<bool>();

            spdlog::info(
                "Button action: {} | Path: {} | {} -> {}",
                button->getName(),
                action,
                before,
                after
            );
        }
        catch (const std::exception& e)
        {
            spdlog::error(
                "Button action failed: {} | Path: {} | Error: {}",
                button->getName(),
                action,
                e.what()
            );
        }
    }
}


bool UILogic::IsPopupRequested(const UIPopUp& popup)
{
    const auto& bind = popup.getOpenBind();

    if (!DM.GetStateManager().HaveState(bind))
    {
        spdlog::error(
            "Popup state not found: {}",
            bind
        );

        return false;
    }

    const auto& state =
        DM.GetStateManager().GetState(bind);

    if (!state.is_boolean())
    {
        spdlog::error(
            "Popup state is not boolean: {}",
            bind
        );

        return false;
    }

    return state.get<bool>();
}


void UILogic::ClosePopup(const UIPopUp& popup)
{
    DM.GetStateManager().SetState(
        popup.getOpenBind(),
        false
    );
}
