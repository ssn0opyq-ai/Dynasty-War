#include "StateManager.h"

StateManager::StateManager()
{
}

bool StateManager::HaveState(
    const std::string& state)
{
    return GetStateIndex(state) >= 0;
}

bool StateManager::SetState(
    const std::string& path,
    const nlohmann::json& value)
{
    int index = GetStateIndex(path);

    if (index < 0)
        return false;

    auto pointer =
        nlohmann::json::json_pointer(path);

    m_StatesConfig[index][pointer] = value;

    return true;
}

void StateManager::SwitchState(const std::string& path)
{
    const auto& state = GetState(path);

    if (!state.is_boolean())
    {
        return;
    }

    SetState(path, !state.get<bool>());
}

const nlohmann::json&
StateManager::GetState(
    const std::string& path
) const
{
    static const nlohmann::json empty{};

    int index = GetStateIndex(path);

    if (index < 0)
        return empty;

    auto pointer =
        nlohmann::json::json_pointer(path);

    return m_StatesConfig.at(index).at(pointer);
}

bool StateManager::Load(
    const nlohmann::json& states)
{
    if (!states.is_object())
        return false;

    if (!states.contains("states") ||
        !states["states"].is_object())
        return false;

    m_StatesConfig.clear();
    m_StatesConfig.push_back(states);

    return true;
}

int StateManager::GetStateIndex(
    const std::string& statePath
) const
{
    int i = 0;

    auto pointer =
        nlohmann::json::json_pointer(statePath);

    for (const auto& stateConfig : m_StatesConfig)
    {
        if (stateConfig.contains(pointer))
            return i;

        ++i;
    }

    return -1;
}
