#pragma once

#include <nlohmann/json.hpp>

#include "IDManager.h"
#include "ConfigManager.h"
#include "StateManager.h"
#include "../ui/UIDataManager.h"
#include "input/BindManager.h"

class DataManager
{
public:

    DataManager();

    IDManager& GetIDManager();
    
    ConfigManager& GetConfigManager();

    StateManager& GetStateManager();

    UIDataManager& GetUIDataManager();

    BindManager& GetBindManager();

    bool Initialize();

private:
    IDManager m_IDManager;

    ConfigManager m_ConfigManager;

    StateManager m_StateManager;

    UIDataManager m_UIDataManager;

    BindManager m_BindManager;

    void AutoLoadProc(const std::string& Type,const std::string& Path);
};