
#include "ConfigNavigator.h"


std::vector<ConfigNode> ConfigNavigator::FindByKey(
    const nlohmann::json& config,
    const std::string& key)
{
    std::vector<ConfigNode> result;

    SearchByKey(
        config,
        nullptr,
        key,
        result
    );

    return result;
}


std::vector<ConfigNode> ConfigNavigator::FindByValue(
    const nlohmann::json& config,
    const nlohmann::json& value)
{
    std::vector<ConfigNode> result;

    SearchByValue(
        config,
        nullptr,
        "",
        value,
        result
    );

    return result;
}


std::vector<ConfigBlock> ConfigNavigator::FindBlocks(
    const nlohmann::json& config,
    const std::string& blockName)
{
    std::vector<ConfigBlock> result;

    SearchBlocks(
        config,
        blockName,
        result
    );

    return result;
}


// Поиск по ключу
void ConfigNavigator::SearchByKey(
    const nlohmann::json& current,
    const nlohmann::json* parent,
    const std::string& key,
    std::vector<ConfigNode>& result)
{
    if (current.is_object())
    {
        for (auto it = current.begin(); it != current.end(); ++it)
        {
            if (it.key() == key)
            {
                result.push_back({
                    &it.value(),
                    &current,
                    it.key()
                    });
            }

            SearchByKey(
                it.value(),
                &current,
                key,
                result
            );
        }
    }

    if (current.is_array())
    {
        for (const auto& item : current)
        {
            SearchByKey(
                item,
                &current,
                key,
                result
            );
        }
    }
}


// Поиск по значению
void ConfigNavigator::SearchByValue(
    const nlohmann::json& current,
    const nlohmann::json* parent,
    const std::string& parentKey,
    const nlohmann::json& value,
    std::vector<ConfigNode>& result)
{
    if (current == value)
    {
        result.push_back({
            &current,
            parent,
            parentKey
            });
    }

    if (current.is_object())
    {
        for (auto it = current.begin(); it != current.end(); ++it)
        {
            SearchByValue(
                it.value(),
                &current,
                it.key(),
                value,
                result
            );
        }
    }

    if (current.is_array())
    {
        for (const auto& item : current)
        {
            SearchByValue(
                item,
                &current,
                "",
                value,
                result
            );
        }
    }
}


// Поиск структурных блоков
void ConfigNavigator::SearchBlocks(
    const nlohmann::json& current,
    const std::string& blockName,
    std::vector<ConfigBlock>& result)
{
    if (current.is_object())
    {
        for (auto it = current.begin(); it != current.end(); ++it)
        {
            if (it.key() == blockName && it.value().is_array())
            {
                for (std::size_t i = 0; i < it.value().size(); ++i)
                {
                    result.push_back({
                        &it.value()[i],
                        &current,
                        it.key(),
                        i
                        });
                }
            }

            SearchBlocks(
                it.value(),
                blockName,
                result
            );
        }
    }

    if (current.is_array())
    {
        for (const auto& item : current)
        {
            SearchBlocks(
                item,
                blockName,
                result
            );
        }
    }
}

std::vector<MutableConfigBlock> ConfigNavigator::FindMutableBlocks(
    nlohmann::json& config,
    const std::string& blockName)
{
    std::vector<MutableConfigBlock> result;

    SearchMutableBlocks(
        config,
        blockName,
        result
    );

    return result;
}


void ConfigNavigator::SearchMutableBlocks(
    nlohmann::json& current,
    const std::string& blockName,
    std::vector<MutableConfigBlock>& result)
{
    if (current.is_object())
    {
        for (auto it = current.begin(); it != current.end(); ++it)
        {
            if (it.key() == blockName && it.value().is_array())
            {
                for (std::size_t i = 0; i < it.value().size(); ++i)
                {
                    result.push_back({
                        &it.value()[i],
                        &current,
                        it.key(),
                        i
                        });
                }
            }

            SearchMutableBlocks(
                it.value(),
                blockName,
                result
            );
        }
    }

    if (current.is_array())
    {
        for (auto& item : current)
        {
            SearchMutableBlocks(
                item,
                blockName,
                result
            );
        }
    }
}