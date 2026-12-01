#include "UIElementParser.h"

#include "UIElement.h"
#include "elements/UIWindow.h"
#include "elements/UIButton.h"

#include "../parsers/ImGuiFlagParser.h"

#include <SFML/Graphics/Color.hpp>

#include <spdlog/spdlog.h>

void UIElementParser::ApplyBaseProperties(UIElement& element, const nlohmann::json& json)
{
    if (json.contains("id"))
    {
        int id = json["id"].get<int>();

        if (id == -1)
        {
            spdlog::error(
                "Unexpected error: invalid ID (-1) for UI element '{}'",
                element.getName()
            );
        }

        element.setID(id);
    }

    if (json.contains("name"))
    {
        element.setName(
            json["name"].get<std::string>()
        );
    }

    if (json.contains("open"))
    {
        const auto& open = json["open"];

        if (open.is_boolean())
        {
            element.setOpen(
                open.get<bool>()
            );
        }

        if (open.is_object())
        {
            if (!open.contains("bind"))
            {
                spdlog::error(
                    "Missing bind for UI element '{}'",
                    element.getName()
                );
            }
            else if (!open["bind"].is_string())
            {
                spdlog::error(
                    "Invalid bind type for UI element '{}'",
                    element.getName()
                );
            }
            else
            {
                const std::string& bind =
                    open["bind"].get_ref<const std::string&>();

                if (
                    bind.empty() ||
                    bind.front() != '/'
                    )
                {
                    spdlog::error(
                        "Invalid JSON Pointer '{}' for UI element '{}'",
                        bind,
                        element.getName()
                    );
                }
                else
                {
                    element.setOpenBind(bind);
                }
            }
        }

        if (
            !open.is_boolean() &&
            !open.is_object()
            )
        {
            spdlog::error(
                "Invalid open property for UI element '{}'",
                element.getName()
            );
        }
    }

    if (json.contains("visible"))
    {
        element.setIsVisible(
            json["visible"].get<bool>()
        );
    }

    if (json.contains("position"))
    {
        element.setPosition(
            {
                json["position"]["x"].get<float>(),
                json["position"]["y"].get<float>()
            });
    }

    if (json.contains("size"))
    {
        element.setSize(
            {
                json["size"]["x"].get<float>(),
                json["size"]["y"].get<float>()
            });
    }

    if (json.contains("flags"))
    {
        if (auto* window =
            dynamic_cast<UIWindow*>(&element))
        {
            window->setWindowFlags(
                ImGuiFlagParser::ParseWindowFlags(
                    json["flags"]
                )
            );
        }
    }

    if (json.contains("color"))
    {
        element.setColor(
            sf::Color(
                json["color"]["r"].get<uint8_t>(),
                json["color"]["g"].get<uint8_t>(),
                json["color"]["b"].get<uint8_t>(),
                json["color"]["a"].get<uint8_t>()
            )
        );
    }

    if (json.contains("layout"))
    {
        const auto& layout =
            json["layout"];

        if (layout.contains("attach"))
        {
            element.setAttachTo(
                layout["attach"].get<std::string>()
            );
        }

        if (layout.contains("side"))
        {
            element.setSide(
                layout["side"].get<std::string>()
            );
        }

        if (layout.contains("padding"))
        {
            const auto& padding =
                layout["padding"];

            if (padding.contains("left"))
            {
                element.setPaddingLeft(
                    padding["left"].get<float>()
                );
            }

            if (padding.contains("right"))
            {
                element.setPaddingRight(
                    padding["right"].get<float>()
                );
            }

            if (padding.contains("top"))
            {
                element.setPaddingTop(
                    padding["top"].get<float>()
                );
            }

            if (padding.contains("bottom"))
            {
                element.setPaddingBottom(
                    padding["bottom"].get<float>()
                );
            }
        }
    }
}

void UIElementParser::ApplyButtonActions(UIButton& button,const nlohmann::json& json)
{
    if (!json.contains("action"))
        return;

    if (!json["action"].is_array())
    {
        spdlog::error(
            "Action must be an array for button '{}'",
            button.getName()
        );
        return;
    }

    std::vector<std::string> actions;

    for (const auto& action : json["action"])
    {
        if (!action.is_string())
        {
            spdlog::error(
                "Invalid action type for button '{}'",
                button.getName()
            );
            continue;
        }

        actions.push_back(
            action.get<std::string>()
        );
    }

    button.addActionList(actions);
}