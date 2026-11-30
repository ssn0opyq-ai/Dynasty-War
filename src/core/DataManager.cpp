#include "DataManager.h"

#include <spdlog/spdlog.h>

#include "../ConfigLoader.h"

#include <cstdlib>

DataManager::DataManager(){
    reservedIDList.clear();
    reservedIDList.insert(-1); // Код непредиденной ошибки 
    reservedIDList.insert(-2); // Код ошибки при попытке зарегистрировать отрицательное число
}

nlohmann::json DataManager::loadConfigList() {
    try
    {
        configList = ConfigLoader::LoadConfigList();

        if (!configList.contains("configs") || !configList["configs"].is_array())
        {
            spdlog::error(
                "ConfigList.json does not contain valid 'configs' array"
            );
            return nullptr;
        }
        return configList;
    }
    catch (const std::exception& e)
    {
        spdlog::error(
            "Failed to load UI config: {}",
            e.what()
        );

        return nullptr;
    }
}

std::vector<std::string> DataManager::loadTypeList() {
    std::vector<std::string> types;
    try
    {
        std::string path;

        types.clear();

        for (const auto& config : configList["configs"])
        {
            if (config.value("name", "") == "UI")
            {
                path = config.value("path", "");
                break;
            }
        }

        if (path.empty())
        {
            spdlog::error("UI config not found in ConfigList.json");
            return types;
        }

        auto typeConfig = ConfigLoader::Load(path);

        if (!typeConfig.is_array())
        {
            spdlog::error("UI types config must be a JSON array");
            return types;
        }

        UITypes = typeConfig.get<std::vector<std::string>>();

        return UITypes;
    }
    catch (const std::exception& e)
    {
        spdlog::error(
            "Failed to load UI config: {}",
            e.what()
        );

        return types;
    }
}

bool DataManager::loadUIPathes() {

    try
    {
        for (const auto& config : configList["configs"])
        {
            if (config.value("type", "") == "UI")
            {
                std::string path = config.value("path", "");

                if (path.empty())
                {
                    spdlog::error("UI config path is empty");
                    return false;
                }

                UIPathes.push_back(path);
            }
        }

        if (UIPathes.empty())
        {
            spdlog::error("No UI configs found in ConfigList.json");
            return false;
        }
        return true;
    }
    catch (const std::exception& e)
    {
        spdlog::error(
            "Failed to get UI config pathes from ConfigList: {}",
            e.what()
        );

        return false;
    }
}

bool DataManager::isUnic(const int& id)
{
    if (!reservedIDList.contains(id))
        return true;
    return false;
}

bool DataManager::isNegative(const int& id)
{
    if (id < 0)
        return true;
    return false;
}

const int DataManager::makeUnicID(const int& id)
{
    int  ID = id;
    while (reservedIDList.contains(ID))
    {
        ID++;
    }
    return ID;
}

void DataManager::registerNewID(const int& id) {
    int ID = id;
    reservedIDList.insert(ID);
}

void DataManager::chekIDs(const std::string& type, nlohmann::json& cfg)
{
    if (!cfg.contains(type))
        return;

    for (auto& element : cfg[type])
    {
        if (element.contains("id"))
        {
            element["id"] = addNewID(element["id"]);
            continue;
        }

        if (!element.contains("name"))
        {
            spdlog::critical("Missing ID and Name. Cannot initialize UI element. Application will terminate.");
            std::exit(EXIT_FAILURE);
        }

        std::string name = element["name"];
        
        int ID = makeUnicID(1);
        ID = addNewID(ID);

        element["id"] = ID;

        spdlog::info("Missing ID detected for '{}'. Automatically assigned ID: {}", name, ID);
    }
}
std::vector<std::string> DataManager::getStatesPathes(
    const std::string& type,
    nlohmann::json& cfg)
{
    // Здесь будем хранить найденные пути к конфигам.
    std::vector<std::string> pathes;

    // Проверяем входные данные:
    // type не должен быть пустым,
    // cfg должен быть JSON-объектом.
    if (type.empty() || !cfg.is_object())
        return pathes;

    // Проверяем, существует ли ключ "configs"
    // и является ли его значение JSON-массивом.
    if (!cfg.contains("configs") || !cfg["configs"].is_array())
        return pathes;

    // Перебираем все записи внутри массива "configs".
    for (const auto& element : cfg["configs"])
    {
        // Сравниваем поле "name" текущей записи
        // с переданным type.
        // Если имена не совпадают — переходим к следующей записи.
        if (element.value("name", "") != type)
            continue;

        // Проверяем, существует ли поле "path"
        // и содержит ли оно строку.
        if (!element.contains("path") || !element["path"].is_string())
            continue;

        // Если все проверки пройдены,
        // добавляем найденный путь в наш вектор.
        pathes.push_back(element["path"].get<std::string>());
    }

    // Возвращаем все найденные пути.
    return pathes;
}

std::vector<nlohmann::json> DataManager::loadStatesConfig(
    const std::vector<std::string>& pths)
{
    std::vector<nlohmann::json> states;

    try
    {
        if (pths.empty()) {
            spdlog::error(
                "Can't load states: no paths provided"
            );
            return states;
        }

        for (const auto& path : pths) {
            if (path.empty()) {
                spdlog::error(
                    "A state config path is empty"
                );
            }
            else {
                states.push_back(ConfigLoader::Load(path.c_str()));
            }
        }

        spdlog::info(
            "States configs loaded successfully. Count: {}",
            states.size()
        );

        return states;
    }
    catch (const std::exception& e)
    {
        spdlog::error(
            "Failed to load States: {}",
            e.what()
        );

        return states;
    }
}

bool DataManager::loadUIConfigs() {
    configList = loadConfigList();
    UITypes = loadTypeList();
    loadUIPathes();
    try
    {
        for (const auto& path : UIPathes) {
            auto cfg = ConfigLoader::Load(path);

            if (!cfg.is_object())
                continue;

            for (const auto& type : UITypes) {
                if (!cfg.contains(type))
                    continue;

                chekIDs(type, cfg);
            }

            UIConfigs.emplace_back(cfg);
        }
       
        spdlog::info("UI config loaded successfully");

        return true;
    }
    catch (const std::exception& e)
    {
        spdlog::error(
            "Failed to load UI config: {}",
            e.what()
        );

        return false;
    }
}

const std::vector<nlohmann::json>& DataManager::getUIConfigList() const {
    return UIConfigs;
}

const std::unordered_set<int>& DataManager::getReservedIDList() const
{
    return reservedIDList;
}

int DataManager::addNewID(const int& id)
{
    int ID = -1;
    bool isNeg = isNegative(id);
    if (isNeg) {
        ID = 0;
        ID = makeUnicID(ID);

        spdlog::warn(
            "Negative values are not allowed as IDs. Original ID: {}, new ID: {}",
            id, ID
        );

        registerNewID(ID);

        return ID;
    }


    bool isunic = isUnic(id);
    if (!isunic) {
        ID = makeUnicID(id);
        registerNewID(ID);
        return ID;
    }

    ID = id;
    registerNewID(ID);

    return ID;
}

bool DataManager::loadStates()
{

    if (!configList.is_object()) {
        spdlog::error("States is not loaded to config");
        return false;
    }
    
    std::vector<std::string> pathes = getStatesPathes("States", configList);

    if (pathes.empty()) {
        spdlog::error("Can't find states config pathes");
        return false;
    }

    StatesConfig = loadStatesConfig(pathes);

    for (const auto& state : StatesConfig)
    {
        if (!state.is_object())
            spdlog::error(
                "Invalid state config detected: expected a JSON object"
            );
    }
            
    return true;
}

const nlohmann::json& DataManager::getState(const std::string& path) const
{
    nlohmann::json::json_pointer pointer(path);

    //spdlog::info("Requested State path: {}", path);
    //spdlog::info("Loaded States JSON: {}", StatesConfig.at(0).dump(2));
    return StatesConfig.at(0).at(pointer);
}

const std::vector<nlohmann::json>& DataManager::getStates() const
{
    return StatesConfig;
}

bool DataManager::setState(
    const std::string& path,
    const nlohmann::json& value)
{
    try
    {
        auto pointer = nlohmann::json::json_pointer(path);

        StatesConfig[0][pointer] = value;

        return true;
    }
    catch (const std::exception& e)
    {
        spdlog::error("Failed to set state: {}", e.what());
        return false;
    }
}

void DataManager::switchState(const std::string& path)
{
    try
    {
        const auto& state = getState(path);

        if (!state.is_boolean())
        {
            spdlog::error(
                "Cannot switch state '{}': value is not boolean",
                path
            );
            return;
        }

        setState(path, !state.get<bool>());
    }
    catch (const std::exception& e)
    {
        spdlog::error(
            "Failed to switch state '{}': {}",
            path,
            e.what()
        );
    }
}
void DataManager::clear() {

    UIConfigs.clear();

    UITypes.clear();

    configList.clear();

    UIPathes.clear();
}