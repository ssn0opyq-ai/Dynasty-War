#pragma once

#include <string>
#include <unordered_map>

#include <imgui.h>
#include <nlohmann/json.hpp>

class ImGuiFlagParser
{
public:

    // ----------------------------------------------------
    // Window Flags
    // Используются в ImGui::Begin(...)
    // ----------------------------------------------------

    static ImGuiWindowFlags ParseWindowFlags(
        const nlohmann::json& flags);

    // ----------------------------------------------------
    // Child Flags
    // Используются в ImGui::BeginChild(...)
    // ----------------------------------------------------

    static ImGuiChildFlags ParseChildFlags(
        const nlohmann::json& flags);

    // ----------------------------------------------------
    // Table Flags
    // Используются в ImGui::BeginTable(...)
    // ----------------------------------------------------

    static ImGuiTableFlags ParseTableFlags(
        const nlohmann::json& flags);

    // ----------------------------------------------------
    // TreeNode Flags
    // Используются в ImGui::TreeNodeEx(...)
    // ----------------------------------------------------

    static ImGuiTreeNodeFlags ParseTreeFlags(
        const nlohmann::json& flags);

private:

    // ----------------------------------------------------
    // Карты соответствий:
    //
    // JSON:
    // "NoResize"
    //
    // ->
    //
    // ImGui:
    // ImGuiWindowFlags_NoResize
    // ----------------------------------------------------

    static const std::unordered_map<
        std::string,
        ImGuiWindowFlags
    > WindowFlagMap;

    static const std::unordered_map<
        std::string,
        ImGuiChildFlags
    > ChildFlagMap;

    static const std::unordered_map<
        std::string,
        ImGuiTableFlags
    > TableFlagMap;

    static const std::unordered_map<
        std::string,
        ImGuiTreeNodeFlags
    > TreeFlagMap;
};