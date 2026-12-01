
#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "UIElement.h"
#include "UIElementFactory.h"

class DataManager;

class UI
{
public:

    bool Load(
        DataManager& dataManager
    );

public:

    UIElement* GetElement(
        const std::string& name
    );

    const UIElement* GetElement(
        const std::string& name
    ) const;

    bool HasElement(
        const std::string& name
    ) const;

public:

    std::unordered_map
        <
        std::string,
        std::unique_ptr<UIElement>
        >& GetElements();

    const std::unordered_map
        <
        std::string,
        std::unique_ptr<UIElement>
        >& GetElements() const;

private:

    bool LoadConfig(
        const nlohmann::json& config
    );

    bool AddElement(
        std::unique_ptr<UIElement> element
    );

private:

    UIElementFactory m_ElementFactory;

    std::unordered_map
        <
        std::string,
        std::unique_ptr<UIElement>
        > m_Elements;
};
