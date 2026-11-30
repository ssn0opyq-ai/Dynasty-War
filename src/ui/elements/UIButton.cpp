#include "UIButton.h"
#include <spdlog/spdlog.h>

const char* UIButton::GetType() const
{
    return "button";
}

const std::vector<std::string>& UIButton::getActionList() const
{
    return actionList;
}

void UIButton::addAction(const std::string& action)
{
    if (action.empty())
        return;

    spdlog::info("Action is added to button {}: {}", getID(), action);

    actionList.push_back(action);

}

void UIButton::addActionList(const std::vector<std::string>& actions)
{
    for (const auto& action : actions)
        addAction(action);

    spdlog::info("Added {} actions to button {}", actions.size(), getID());
}
