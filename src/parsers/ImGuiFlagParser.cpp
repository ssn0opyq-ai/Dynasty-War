#include "ImGuiFlagParser.h"

//
// Window Flags
//

const std::unordered_map<
    std::string,
    ImGuiWindowFlags
>
ImGuiFlagParser::WindowFlagMap =
{
    { "NoTitleBar", ImGuiWindowFlags_NoTitleBar },
    { "NoResize", ImGuiWindowFlags_NoResize },
    { "NoMove", ImGuiWindowFlags_NoMove },
    { "NoScrollbar", ImGuiWindowFlags_NoScrollbar },
    { "NoScrollWithMouse", ImGuiWindowFlags_NoScrollWithMouse },
    { "NoCollapse", ImGuiWindowFlags_NoCollapse },
    { "AlwaysAutoResize", ImGuiWindowFlags_AlwaysAutoResize },
    { "NoBackground", ImGuiWindowFlags_NoBackground },
    { "NoSavedSettings", ImGuiWindowFlags_NoSavedSettings },
    { "NoMouseInputs", ImGuiWindowFlags_NoMouseInputs },
    { "MenuBar", ImGuiWindowFlags_MenuBar },
    { "HorizontalScrollbar", ImGuiWindowFlags_HorizontalScrollbar },
    { "NoFocusOnAppearing", ImGuiWindowFlags_NoFocusOnAppearing },
    { "NoBringToFrontOnFocus", ImGuiWindowFlags_NoBringToFrontOnFocus },
    { "AlwaysVerticalScrollbar", ImGuiWindowFlags_AlwaysVerticalScrollbar },
    { "AlwaysHorizontalScrollbar", ImGuiWindowFlags_AlwaysHorizontalScrollbar },
    { "NoNavInputs", ImGuiWindowFlags_NoNavInputs },
    { "NoNavFocus", ImGuiWindowFlags_NoNavFocus },
    { "UnsavedDocument", ImGuiWindowFlags_UnsavedDocument },

    // Composite Flags

    { "NoNav", ImGuiWindowFlags_NoNav },
    { "NoDecoration", ImGuiWindowFlags_NoDecoration },
    { "NoInputs", ImGuiWindowFlags_NoInputs }
};

//
// Child Flags
// Пока заполняй по мере необходимости.
//

const std::unordered_map<
    std::string,
    ImGuiChildFlags
>
ImGuiFlagParser::ChildFlagMap =
{
};

//
// Table Flags
//

const std::unordered_map<
    std::string,
    ImGuiTableFlags
>
ImGuiFlagParser::TableFlagMap =
{
};

//
// TreeNode Flags
//

const std::unordered_map<
    std::string,
    ImGuiTreeNodeFlags
>
ImGuiFlagParser::TreeFlagMap =
{
};

//
// Parse Window Flags
//

ImGuiWindowFlags
ImGuiFlagParser::ParseWindowFlags(
    const nlohmann::json& flags)
{
    ImGuiWindowFlags result = 0;

    for (const auto& value : flags)
    {
        const std::string flagName = value;

        const auto it =
            WindowFlagMap.find(flagName);

        if (it != WindowFlagMap.end())
        {
            result |= it->second;
        }
    }

    return result;
}

//
// Parse Child Flags
//

ImGuiChildFlags
ImGuiFlagParser::ParseChildFlags(
    const nlohmann::json& flags)
{
    ImGuiChildFlags result = 0;

    for (const auto& value : flags)
    {
        const std::string flagName = value;

        const auto it =
            ChildFlagMap.find(flagName);

        if (it != ChildFlagMap.end())
        {
            result |= it->second;
        }
    }

    return result;
}

//
// Parse Table Flags
//

ImGuiTableFlags
ImGuiFlagParser::ParseTableFlags(
    const nlohmann::json& flags)
{
    ImGuiTableFlags result = 0;

    for (const auto& value : flags)
    {
        const std::string flagName = value;

        const auto it =
            TableFlagMap.find(flagName);

        if (it != TableFlagMap.end())
        {
            result |= it->second;
        }
    }

    return result;
}

//
// Parse Tree Flags
//

ImGuiTreeNodeFlags
ImGuiFlagParser::ParseTreeFlags(
    const nlohmann::json& flags)
{
    ImGuiTreeNodeFlags result = 0;

    for (const auto& value : flags)
    {
        const std::string flagName = value;

        const auto it =
            TreeFlagMap.find(flagName);

        if (it != TreeFlagMap.end())
        {
            result |= it->second;
        }
    }

    return result;
}