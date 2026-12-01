
#pragma once

#include <nlohmann/json.hpp>

#include <string>
#include <vector>
#include <cstddef>

struct MutableConfigBlock
{
    nlohmann::json* element = nullptr;
    nlohmann::json* owner = nullptr;

    std::string key;
    std::size_t index = 0;
};

struct ConfigNode
{
    const nlohmann::json* value = nullptr;
    const nlohmann::json* parent = nullptr;

    std::string key;
};

struct ConfigBlock
{
    const nlohmann::json* element = nullptr;

    // Объект, внутри которого объявлен блок.
    const nlohmann::json* owner = nullptr;

    // Имя структурного блока: window, widget, popUp...
    std::string key;

    // Позиция элемента внутри массива.
    std::size_t index = 0;
};

class ConfigNavigator
{
public:

    /**
 * @brief Recursively searches the entire JSON hierarchy for objects matching the specified key.
 *
 * Traverses all nested objects and arrays, collecting every occurrence of the specified key.
 *
 * @param config Root JSON configuration to search.
 * @param key Key name to locate.
 *
 * @return A collection of ConfigNode objects containing pointers to the matching JSON values,
 *         their immediate parent objects, and the matched key names.
 *
 * @note Search includes all nesting levels. Multiple matches are possible.
 */
    static std::vector<ConfigNode> FindByKey(
        const nlohmann::json& config,
        const std::string& key
    );

    /**
     * @brief Recursively searches the entire JSON hierarchy for values equal to the specified value.
     *
     * Traverses all nested objects and arrays, collecting every exact JSON value match,
     * regardless of the key associated with that value.
     *
     * @param config Root JSON configuration to search.
     * @param value JSON value to locate.
     *
     * @return A collection of ConfigNode objects containing pointers to the matching values,
     *         their immediate parent objects, and their associated parent keys.
     *
     * @note Search includes all nesting levels. Multiple matches are possible.
     */
    static std::vector<ConfigNode> FindByValue(
        const nlohmann::json& config,
        const nlohmann::json& value
    );

    /**
     * @brief Recursively searches for structural blocks identified by their key.
     *
     * Locates arrays associated with the specified block name and collects
     * their direct elements while preserving the owning JSON object.
     *
     * @param config Root JSON configuration to search.
     * @param blockName Name of the structural block to locate (e.g. "window", "widget").
     *
     * @return A collection of ConfigBlock objects containing pointers to each direct
     *         block element, its owning JSON object, the block key, and its array index.
     *
     * @note Only matching keys with array values are considered structural blocks.
     *       Nested blocks are discovered recursively.
     */
    static std::vector<ConfigBlock> FindBlocks(
        const nlohmann::json& config,
        const std::string& blockName
    );

    /**
 * @brief Recursively searches for mutable structural blocks identified by the specified key.
 *
 * Traverses the entire JSON hierarchy, including nested objects and arrays,
 * and collects direct elements of every array associated with the specified block name.
 *
 * Unlike FindBlocks(), this method provides mutable pointers to the matched elements
 * and their owning JSON objects, allowing the caller to modify the original configuration.
 *
 * @param config Mutable root JSON configuration to search.
 * @param blockName Name of the structural block to locate (e.g. "window", "widget").
 *
 * @return A collection of MutableConfigBlock objects containing pointers to each
 *         direct block element, its owning JSON object, the block key, and its array index.
 *
 * @note Only matching keys with array values are considered structural blocks.
 *       Nested blocks are discovered recursively.
 *
 * @warning Returned pointers are non-owning and remain valid only while the original
 *          JSON configuration exists and its structure is not modified in a way
 *          that invalidates references.
 */
    static std::vector<MutableConfigBlock> FindMutableBlocks(
        nlohmann::json& config,
        const std::string& blockName
    );
private:

    static void SearchByKey(
        const nlohmann::json& current,
        const nlohmann::json* parent,
        const std::string& key,
        std::vector<ConfigNode>& result
    );

    static void SearchByValue(
        const nlohmann::json& current,
        const nlohmann::json* parent,
        const std::string& parentKey,
        const nlohmann::json& value,
        std::vector<ConfigNode>& result
    );

    static void SearchBlocks(
        const nlohmann::json& current,
        const std::string& blockName,
        std::vector<ConfigBlock>& result
    );

    static void SearchMutableBlocks(
        nlohmann::json & current,
        const std::string & blockName,
        std::vector<MutableConfigBlock>&result
    );
};
