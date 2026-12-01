#pragma once

#include <nlohmann/json.hpp>
#include <unordered_set>
#include <string>

class IDManager
{
public:

    IDManager();

    bool IsUnique(const int& id);
    bool isNegative(const int& id);

    const int MakeUniqueID(const int& id);

    void RegisterNewID(const int& id);

    void CheckIDs(
        const std::string& type,
        nlohmann::json& cfg
    );

    int AddNewID(const int& id);

    bool Contains(const int& id);

private:

    std::unordered_set<int> m_reservedIDList;
};