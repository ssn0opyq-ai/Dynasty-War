
#include "UIElementFactory.h"

#include <spdlog/spdlog.h>

#include "elements/UIWindow.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"


std::unique_ptr<UIElement> UIElementFactory::Create(
    const std::string& type,
    const nlohmann::json& config,
    const int& parentId)
{
    if (type == "window")
        return CreateWindow(config);

    if (type == "button")
        return CreateButton(config, parentId);

    if (type == "popUp")
        return CreatePopUp(config);

    spdlog::error(
        "UIElementFactory: Unknown element type '{}'",
        type
    );

    return nullptr;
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
    const nlohmann::json& config,
    const int& parentId)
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

    button->setParentID(parentId);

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
