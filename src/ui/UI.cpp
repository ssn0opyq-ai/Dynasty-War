
#include "UI.h"

#include <spdlog/spdlog.h>

#include "../core/DataManager.h"
#include "../core/ConfigNavigator.h"


bool UI::Load(
    DataManager& dataManager)
{
    try
    {
        m_Elements.clear();

        const auto& configs =
            dataManager.GetUIDataManager().GetConfigs();

        for (const auto& config : configs)
        {
            if (!LoadConfig(config))
            {
                m_Elements.clear();
                return false;
            }
        }

        spdlog::info(
            "UI loaded successfully. Elements count: {}",
            m_Elements.size()
        );

        return true;
    }
    catch (const std::exception& e)
    {
        m_Elements.clear();

        spdlog::error(
            "Failed to load UI: {}",
            e.what()
        );

        return false;
    }
}


bool UI::LoadConfig(
    const nlohmann::json& config)
{
    // Validate structural blocks before processing them.
    const auto validateBlocks =
        [](const nlohmann::json& source, const std::string& key)
        {
            const auto nodes =
                ConfigNavigator::FindByKey(source, key);

            for (const auto& node : nodes)
            {
                if (!node.value || !node.value->is_array())
                {
                    spdlog::error(
                        "UI config: '{}' must be an array",
                        key
                    );

                    return false;
                }
            }

            return true;
        };


    if (!validateBlocks(config, "popUp"))
        return false;

    if (!validateBlocks(config, "window"))
        return false;


    // Load popups.
    const auto popUps =
        ConfigNavigator::FindBlocks(config, "popUp");

    for (const auto& block : popUps)
    {
        if (!block.element || !block.element->is_object())
        {
            spdlog::error(
                "Invalid popup configuration"
            );

            return false;
        }

        auto element = m_ElementFactory.Create(
            "popUp",
            *block.element
        );

        if (!AddElement(std::move(element)))
            return false;
    }


    // Load windows and their nested widgets.
    const auto windows =
        ConfigNavigator::FindBlocks(config, "window");

    for (const auto& windowBlock : windows)
    {
        if (!windowBlock.element ||
            !windowBlock.element->is_object())
        {
            spdlog::error(
                "Invalid window configuration"
            );

            return false;
        }

        auto window = m_ElementFactory.Create(
            "window",
            *windowBlock.element
        );

        if (!AddElement(std::move(window)))
            return false;


        // Widgets are searched inside their owning window.
        if (!validateBlocks(*windowBlock.element, "widget"))
            return false;

        const auto widgets =
            ConfigNavigator::FindBlocks(
                *windowBlock.element,
                "widget"
            );

        for (const auto& widgetBlock : widgets)
        {
            if (!widgetBlock.element ||
                !widgetBlock.element->is_object())
            {
                spdlog::error(
                    "Invalid widget configuration"
                );

                return false;
            }

            const auto& widgetConfig =
                *widgetBlock.element;

            if (!widgetConfig.contains("type"))
                continue;

            if (!widgetConfig["type"].is_string())
            {
                spdlog::error(
                    "Invalid widget type"
                );

                return false;
            }

            const std::string type =
                widgetConfig["type"].get<std::string>();

            // The owner is the object containing this widget block.
            const int parentId =
                widgetBlock.owner
                ? widgetBlock.owner->value("id", -1)
                : -1;

            auto widget = m_ElementFactory.Create(
                type,
                widgetConfig,
                parentId
            );

            if (!AddElement(std::move(widget)))
                return false;
        }
    }

    return true;
}


bool UI::AddElement(
    std::unique_ptr<UIElement> element)
{
    if (!element)
        return false;

    const std::string& name =
        element->getName();

    if (m_Elements.find(name) != m_Elements.end())
    {
        spdlog::error(
            "Duplicate UI element name: '{}'",
            name
        );

        return false;
    }

    spdlog::info(
        "Loaded UI element: {} | Type: {}",
        name,
        element->GetType()
    );

    m_Elements.emplace(
        name,
        std::move(element)
    );

    return true;
}


// Element accessors

UIElement* UI::GetElement(
    const std::string& name)
{
    auto it = m_Elements.find(name);

    if (it == m_Elements.end())
        return nullptr;

    return it->second.get();
}


const UIElement* UI::GetElement(
    const std::string& name) const
{
    auto it = m_Elements.find(name);

    if (it == m_Elements.end())
        return nullptr;

    return it->second.get();
}


bool UI::HasElement(
    const std::string& name) const
{
    return m_Elements.find(name) != m_Elements.end();
}


std::unordered_map
<
    std::string,
    std::unique_ptr<UIElement>
>& UI::GetElements()
{
    return m_Elements;
}


const std::unordered_map
<
    std::string,
    std::unique_ptr<UIElement>
>& UI::GetElements() const
{
    return m_Elements;
}
