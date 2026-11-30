#pragma once

#include <string>

#include <nlohmann/json.hpp>

class ConfigLoader
{
public:

    // Загрузить любой json файл
    static nlohmann::json Load(const std::string& path);

    // Проверить существование файла
    static bool Exists(const std::string& path);

    // Загрузить список конфигов
    static nlohmann::json LoadConfigList();

private:

    static constexpr const char* CONFIG_LIST_PATH =
        "config/ConfigList.json";
};