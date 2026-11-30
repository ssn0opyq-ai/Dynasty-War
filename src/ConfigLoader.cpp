#include "ConfigLoader.h"

#include <fstream>
#include <filesystem>
#include <stdexcept>

#include <spdlog/spdlog.h>

bool ConfigLoader::Exists(const std::string& path)
{
    return std::filesystem::exists(path);
}

nlohmann::json ConfigLoader::Load(const std::string& path)
{
    spdlog::info("Loading config: {}", path);

    if (!Exists(path))
    {
        spdlog::error("Config not found: {}", path);

        throw std::runtime_error(
            "Config file not found: " + path
        );
    }

    std::ifstream file(path);

    if (!file.is_open())
    {
        spdlog::error("Failed to open config: {}", path);

        throw std::runtime_error(
            "Failed to open config: " + path
        );
    }

    nlohmann::json jsonData;

    file >> jsonData;

    spdlog::info("Config loaded successfully: {}", path);

    return jsonData;
}

nlohmann::json ConfigLoader::LoadConfigList()
{
    return Load(CONFIG_LIST_PATH);
}