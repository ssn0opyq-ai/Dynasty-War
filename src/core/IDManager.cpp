#include "IDManager.h"

#include <spdlog/spdlog.h>
#include <cstdlib>

#include "ConfigNavigator.h"

IDManager::IDManager()
{
    m_reservedIDList.insert(-1);
    m_reservedIDList.insert(-2);
}

bool IDManager::IsUnique(const int& id)
{

    if (!m_reservedIDList.contains(id))
        return true;
    return false;

}

bool IDManager::isNegative(const int& id)
{
    if (id < 0)
        return true;
    return false;
}

const int IDManager::MakeUniqueID(const int& id)
{
    int  ID = id;
    while (m_reservedIDList.contains(ID))
    {
        ID++;
    }
    return ID;
}

void IDManager::RegisterNewID(const int& id)
{
    int ID = id;
    m_reservedIDList.insert(ID);
}

void IDManager::CheckIDs(
    const std::string& type,
    nlohmann::json& cfg)
{
    const auto elements =
        ConfigNavigator::FindMutableBlocks(cfg, type);

    for (const auto& block : elements)
    {
        if (!block.element || !block.element->is_object())
            continue;

        auto& element = *block.element;

        if (element.contains("id"))
        {
            if (!element["id"].is_number_integer())
            {
                spdlog::critical(
                    "Invalid ID type in config block '{}'",
                    type
                );

                std::exit(EXIT_FAILURE);
            }

            element["id"] = AddNewID(
                element["id"].get<int>()
            );

            continue;
        }

        if (!element.contains("name") ||
            !element["name"].is_string())
        {
            spdlog::critical(
                "Missing ID and valid Name in config block '{}'. Application will terminate.",
                type
            );

            std::exit(EXIT_FAILURE);
        }

        const std::string name =
            element["name"].get<std::string>();

        const int ID = AddNewID(
            MakeUniqueID(1)
        );

        element["id"] = ID;

        spdlog::info(
            "Missing ID detected for '{}'. Automatically assigned ID: {}",
            name,
            ID
        );
    }
}

int IDManager::AddNewID(const int& id)
{
    int ID = -1;
    bool isNeg = isNegative(id);
    if (isNeg) {
        ID = 0;
        ID = MakeUniqueID(ID);

        spdlog::warn(
            "Negative values are not allowed as IDs. Original ID: {}, new ID: {}",
            id, ID
        );

        RegisterNewID(ID);

        return ID;
    }


    bool isunic = IsUnique(id);
    if (!isunic) {
        ID = MakeUniqueID(id);
        RegisterNewID(ID);
        return ID;
    }

    ID = id;
    RegisterNewID(ID);

    return ID;
}

bool IDManager::Contains(const int& id)
{
    if (m_reservedIDList.contains(id))
        return true;

    return false;
}
