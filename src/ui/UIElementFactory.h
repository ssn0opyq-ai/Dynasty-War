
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

    std::unique_ptr<UIElement> Create(
        const std::string& type,
        const nlohmann::json& config,
        const int& parentId = 0
    );

private:

    UIElementParser m_UIElementParser;

    std::unique_ptr<UIElement> CreateWindow(
        const nlohmann::json& config
    );

    std::unique_ptr<UIElement> CreateButton(
        const nlohmann::json& config,
        const int& parentId
    );

    std::unique_ptr<UIElement> CreatePopUp(
        const nlohmann::json& config
    );
};
