#include "UIElementFactory.h"

#include <spdlog/spdlog.h>

#include "elements/UIWindow.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"
#include "elements/UIInput.h"
#include "elements/UIText.h"


std::unique_ptr<UIElement> UIElementFactory::Create(
    const std::string& type,
    const nlohmann::json& config,
    const int& parentId)
{
    std::unique_ptr<UIElement> element;

    if (type == "window")
        element = CreateWindow(config);

    else if (type == "button")
        element = CreateButton(config);

    else if (type == "popUp")
        element = CreatePopUp(config);

    else if (type == "input")
        element = CreateInput(config);

    else if (type == "text")
        element = CreateText(config);

    else
    {
        spdlog::error(
            "UIElementFactory: Unknown element type '{}'",
            type
        );

        return nullptr;
    }

    // One place for the parent link, for every element type.
    if (element)
        element->setParentID(parentId);

    return element;
}


std::unique_ptr<UIElement> UIElementFactory::CreateWindow(
    const nlohmann::json& config)
{
    auto window = std::make_unique<UIWindow>();

    m_UIElementParser.ApplyBaseProperties(
        *window,
        config
    );

    return window;
}


std::unique_ptr<UIElement> UIElementFactory::CreateButton(
    const nlohmann::json& config)
{
    auto button = std::make_unique<UIButton>();

    m_UIElementParser.ApplyBaseProperties(
        *button,
        config
    );

    m_UIElementParser.ApplyButtonActions(
        *button,
        config
    );

    return button;
}


std::unique_ptr<UIElement> UIElementFactory::CreatePopUp(
    const nlohmann::json& config)
{
    auto popUp = std::make_unique<UIPopUp>();

    m_UIElementParser.ApplyBaseProperties(
        *popUp,
        config
    );

    return popUp;
}

std::unique_ptr<UIElement> UIElementFactory::CreateInput(const nlohmann::json& config)
{
    auto input = std::make_unique< UIInput>();

    m_UIElementParser.ApplyBaseProperties(
        *input,
        config
    );

    m_UIElementParser.ApplyInputProperties(
        *input,
        config
    );

    return input;
}

std::unique_ptr<UIElement> UIElementFactory::CreateText(const nlohmann::json& config)
{
    auto text = std::make_unique<UIText>();

    m_UIElementParser.ApplyBaseProperties(
        *text,
        config
    );

    m_UIElementParser.ApplyTextProperties(
        *text,
        config
    );

    return text;
}
