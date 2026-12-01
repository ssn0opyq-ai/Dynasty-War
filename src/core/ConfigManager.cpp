#include "ConfigManager.h"

#include "../ConfigLoader.h"

ConfigManager::ConfigManager()
{
}

bool ConfigManager::buildConfigMap()
{
    if (!loadConfigList())
        return false;

    configMap.clear();

    for (const auto& block : configList["configs"])
    {
        registerConfig(block);
    }

    return true;
}


bool ConfigManager::containsType(
    const std::string& type
) const
{
    return configMap.contains(type);
}

const std::vector<ConfigEntry>&
ConfigManager::GetConfigsByType(
    const std::string& type
) const
{
    return configMap.at(type);
}

std::vector<std::string>
ConfigManager::getAllConfigType() const
{
    std::vector<std::string> result;

    for (const auto& [type, configs] : configMap)
    {
        result.push_back(type);
    }

    return result;
}

bool ConfigManager::loadConfigList()
{
    configList =
        ConfigLoader::LoadConfigList();

    return configList.is_object();
}

void ConfigManager::registerConfig(
    const nlohmann::json& json
)
{
    if (!json.contains("type"))
        return;

    if (!json.contains("path"))
        return;

    ConfigEntry entry;

    entry.path =
        json["path"].get<std::string>();

    if (entry.path.empty())
        return;

    if (json.contains("autoload"))
    {
        entry.autoload =
            json["autoload"].get<bool>();
    }

    const std::string type =
        json["type"].get<std::string>();

    configMap[type].push_back(
        std::move(entry)
    );
}