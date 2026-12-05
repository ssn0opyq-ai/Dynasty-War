#include "DataManager.h"

#include "../ConfigLoader.h"

#include <algorithm>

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

BindManager& DataManager::GetBindManager()
{
    return m_BindManager;
}

bool DataManager::Initialize()
{
    try
    {
        if (!GetConfigManager().buildConfigMap())
            return false;

        const std::vector<std::string> allTypes =
            GetConfigManager().getAllConfigType();

        if (allTypes.empty())
            return false;

        // The config map is unordered, but some types depend on others:
        // UI needs the block names from List. So the order is fixed here.
        static const std::vector<std::string> priority =
        {
            "List",
            "States",
            "UI",
            "Binds"
        };

        std::vector<std::string> ordered;

        for (const auto& type : priority)
        {
            if (std::find(allTypes.begin(), allTypes.end(), type)
                != allTypes.end())
                ordered.push_back(type);
        }

        for (const auto& type : allTypes)
        {
            if (std::find(priority.begin(), priority.end(), type)
                == priority.end())
                ordered.push_back(type);
        }

        for (const auto& type : ordered) {
            const auto& configs = GetConfigManager().GetConfigsByType(type);

            for (const auto& config : configs)
                if (config.autoload) {
                    AutoLoadProc(type, config.path);
                }
        }

        return true;
    }
    catch (const std::exception& e)
    {
        spdlog::error("Failed to initialize data: {}", e.what());

        return false;
    }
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

    if (type == "Binds") {
        GetBindManager().LoadBinds(config);
    }
}
