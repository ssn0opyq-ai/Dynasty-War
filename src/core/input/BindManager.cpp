#include "BindManager.h"

#include <spdlog/spdlog.h>

#include "BindEvaluator.h"
#include "../ConfigNavigator.h"

BindManager::BindManager()
{
    NO_KEY = -1;
    INVALID_KEY = -2;
}

bool BindManager::LoadBinds(const nlohmann::json& binds)
{
    if (!binds.is_object())
    {
        spdlog::error("Binds config root must be an object");
        return false;
    }

    m_binds.clear();

    for (const auto& [category, bindsList] : binds.items())
    {
        if (!bindsList.is_array())
            continue;

        for (const auto& bindJson : bindsList)
        {
            Bind bind;

            if (
                bindJson.contains("key") &&
                bindJson["key"].is_array()
                )
            {
                for (const auto& key : bindJson["key"])
                {
                    if (!key.is_number_integer())
                    {
                        spdlog::warn(
                            "Bind in '{}': key must be an integer",
                            category
                        );

                        bind.Keys.push_back(INVALID_KEY);
                        continue;
                    }

                    bind.Keys.push_back(key.get<int>());
                }
            }

            // No keys = not assigned yet. Such a bind never triggers.
            if (bind.Keys.empty())
            {
                bind.Keys.push_back(
                    NO_KEY
                );
            }

            if (
                bindJson.contains("trigger") &&
                bindJson["trigger"].is_string()
                )
            {
                bind.Trigger =
                    bindJson["trigger"]
                    .get<std::string>();

                std::string unknown;

                bind.TriggerMask =
                    BindEvaluator::ParseTrigger(
                        bind.Trigger,
                        &unknown
                    );

                if (!unknown.empty())
                {
                    spdlog::warn(
                        "Bind in '{}': unknown trigger '{}'",
                        category,
                        unknown
                    );
                }

                if (bind.TriggerMask == TriggerNone)
                {
                    spdlog::warn(
                        "Bind in '{}': trigger '{}' is empty, using 'press'",
                        category,
                        bind.Trigger
                    );

                    bind.TriggerMask = TriggerPress;
                }
            }

            if (
                bindJson.contains("action") &&
                bindJson["action"].is_array()
                )
            {
                for (const auto& action : bindJson["action"])
                {
                    if (action.is_string())
                        bind.Action.push_back(
                            action.get<std::string>()
                        );
                }
            }

            m_binds[category].push_back(
                std::move(bind)
            );
        }
    }

    return true;
}

const std::unordered_map<std::string, std::vector<Bind>>&
BindManager::GetBinds() const
{
    return m_binds;
}
