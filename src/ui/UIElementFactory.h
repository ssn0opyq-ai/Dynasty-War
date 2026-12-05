#pragma once

#include <memory>
#include <string>

#include <nlohmann/json.hpp>

#include "UIElement.h"
#include "UIElementParser.h"

class UIElementFactory
{
public:

    UIElementFactory() = default;

    // Creates an element of the given type and links it to its parent.
    // parentId = -1 means a top-level element.
    std::unique_ptr<UIElement> Create(
        const std::string& type,
        const nlohmann::json& config,
        const int& parentId = -1
    );

private:

    UIElementParser m_UIElementParser;

    std::unique_ptr<UIElement> CreateWindow(
        const nlohmann::json& config
    );

    std::unique_ptr<UIElement> CreateButton(
        const nlohmann::json& config
    );

    std::unique_ptr<UIElement> CreatePopUp(
        const nlohmann::json& config
    );

    std::unique_ptr<UIElement> CreateInput(
        const nlohmann::json& config
    );

    std::unique_ptr<UIElement> CreateText(
        const nlohmann::json& config
    );
};
