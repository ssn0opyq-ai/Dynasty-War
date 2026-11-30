#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "../core/DataManager.h"

#include "UIElement.h"
#include "elements/UIWindow.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"

class UI
{
public:

    bool Load(
        const DataManager& dataManager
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

private:
    // temp block have to be refactored for tamplate
    void CreateWindow(
        const nlohmann::json& jsonWindow
    );

    // widget in same config
    void createButton(const int& parentId,const nlohmann::json& config);
    void ApplyButtonActions(UIButton& button, 
        const nlohmann::json& json
    );

    void createPopUp(const nlohmann::json& jpop);
private:

    void ApplyBaseProperties(
        UIElement& element,
        const nlohmann::json& json
    );

private:

    std::unordered_map
        <
        std::string,
        std::unique_ptr<UIElement>
        > m_Elements;
};
