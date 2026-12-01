#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <unordered_map>

struct ConfigEntry
{
    std::string path;
    bool autoload = false;
};

class ConfigManager
{
public:

    ConfigManager();

    bool buildConfigMap();

    bool containsType(
        const std::string& type
    ) const;

    const std::vector<ConfigEntry>& GetConfigsByType(
        const std::string& type
    ) const;

    std::vector<std::string> getAllConfigType() const;

private:

    bool loadConfigList();

    void registerConfig(
        const nlohmann::json& json
    );

private:

    nlohmann::json configList;

    std::unordered_map<
        std::string,
        std::vector<ConfigEntry>
    > configMap;
};