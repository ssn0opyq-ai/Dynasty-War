#include "DataManager.h"

#include "../ConfigLoader.h"

#include <spdlog/spdlog.h>

DataManager::DataManager(){
   
}

IDManager& DataManager::GetIDManager()
{
    return m_IDManager;
}

ConfigManager& DataManager::GetConfigManager()
{
    return m_ConfigManager;
}

StateManager& DataManager::GetStateManager()
{
    return m_StateManager;
}

UIDataManager& DataManager::GetUIDataManager()
{
    return m_UIDataManager;
}

bool DataManager::Initialize()
{
    if (!GetConfigManager().buildConfigMap())
        return false;

    std::vector<std::string> allTypes = GetConfigManager().getAllConfigType();

    if (allTypes.empty())
        return false;

    for (const auto& type : allTypes) {
        auto& configs = GetConfigManager().GetConfigsByType(type);
        for(const auto& config:configs)
            if (config.autoload) {
                AutoLoadProc(type, config.path);
            }
            
    }
    return true;
}

void DataManager::AutoLoadProc(const std::string& type, const std::string& path)
{
    nlohmann::json config = ConfigLoader::Load(path);

    if (config.is_null())
        return;

    if (type == "List") {
        if (config.is_array())
            for (const auto& jtype : config) {
                std::string stype = jtype.get<std::string>();
                if (stype.empty())
                    continue;
                GetUIDataManager().AddUIType(stype);
            }
    }

    if (type == "States") {
        GetStateManager().Load(config);
    }

    if (type == "UI") {
        auto& types = GetUIDataManager().GetUITypesList();
        for (const auto& type : types)
            GetIDManager().CheckIDs(type, config);

        GetUIDataManager().AddUIConfig(config);
    }
}

