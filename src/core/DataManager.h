#pragma once

#include <unordered_map>
#include <string>
#include <unordered_set>

#include <nlohmann/json.hpp>

class DataManager
{
public:

    DataManager();

private:
    nlohmann::json loadConfigList();

    std::vector<std::string> loadTypeList();

    bool loadUIPathes();

    /// ID ///
    bool isUnic(const int& id);
    bool isNegative(const int& id);
    const int makeUnicID(const int& id);
    void registerNewID(const int& id);
    void chekIDs(const std::string& type, nlohmann::json& cfg);

    /// States///
    std::vector<std::string> getStatesPathes(const std::string& type, nlohmann::json& cfg);
    std::vector<nlohmann::json> loadStatesConfig(const std::vector<std::string>& pths);

public:

    bool loadUIConfigs();

    const std::vector<nlohmann::json>& getUIConfigList() const;
    const std::unordered_set<int>& getReservedIDList() const;

    int addNewID(const int& id);

    bool loadStates();

    const nlohmann::json& getState(const std::string& path) const;
    const std::vector<nlohmann::json>& getStates() const;
    bool setState(const std::string& path, const nlohmann::json& value);

    void switchState(const std::string& path);
    void clear();

private:

    std::vector <nlohmann::json> UIConfigs;

    std::vector<std::string> UITypes;

    nlohmann::json configList;

    std::vector<std::string> UIPathes;

    std::unordered_set<int> reservedIDList;

    std::vector<nlohmann::json> StatesConfig;
};