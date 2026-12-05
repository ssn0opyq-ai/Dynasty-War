#include "UIElementParser.h"

#include "UIElement.h"
#include "elements/UIWindow.h"
#include "elements/UIButton.h"
#include "elements/UIText.h"
#include "elements/UIInput.h"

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
        const auto& layoutJson =
            json["layout"];

        //
        // OLD LAYOUT SYSTEM
        //

        if (layoutJson.contains("attach"))
        {
            // A name or an ID. It is turned into an ID after loading.
            const auto& attach = layoutJson["attach"];

            if (attach.is_string())
            {
                element.setAttachTo(
                    attach.get<std::string>()
                );
            }
            else if (attach.is_number_integer())
            {
                element.setAttachTo(
                    std::to_string(attach.get<int>())
                );
            }
            else
            {
                spdlog::error(
                    "Invalid attach type for UI element '{}'",
                    element.getName()
                );
            }
        }

        if (layoutJson.contains("side"))
        {
            element.setSide(
                layoutJson["side"].get<std::string>()
            );
        }

        if (layoutJson.contains("padding"))
        {
            const auto& padding =
                layoutJson["padding"];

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

        //
        // NEW ANCHOR LAYOUT SYSTEM
        //

        Layout newLayout;

        if (layoutJson.contains("anchor"))
        {
            newLayout.Anchor =
                layoutJson["anchor"].get<std::string>();
        }

        if (layoutJson.contains("left"))
        {
            newLayout.Left =
                layoutJson["left"].get<float>();
        }

        if (layoutJson.contains("right"))
        {
            newLayout.Right =
                layoutJson["right"].get<float>();
        }

        if (layoutJson.contains("top"))
        {
            newLayout.Top =
                layoutJson["top"].get<float>();
        }

        if (layoutJson.contains("bottom"))
        {
            newLayout.Bottom =
                layoutJson["bottom"].get<float>();
        }

        if (layoutJson.contains("width"))
        {
            newLayout.Width =
                layoutJson["width"].get<float>();
        }

        if (layoutJson.contains("height"))
        {
            newLayout.Height =
                layoutJson["height"].get<float>();
        }

        
            element.setLayout(
            newLayout
        );

    }
};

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

void UIElementParser::ApplyTextProperties(UIText& text, const nlohmann::json& json)
{
    // Not "size": that one is the width and height of the element.
    if (json.contains("fontSize"))
    {
        if (json["fontSize"].is_number())
        {
            text.SetSize(
                json["fontSize"].get<int>()
            );
        }
        else
        {
            spdlog::error(
                "fontSize must be a number for text '{}'",
                text.getName()
            );
        }
    }

    // Without a color the default text color of ImGui is used.
    // Alpha 0 means invisible text.
    if (json.contains("color"))
        text.SetUseColor(true);

    if (json.contains("autoscroll") && json["autoscroll"].is_boolean())
        text.SetAutoScroll(json["autoscroll"].get<bool>());

    if (json.contains("refresh"))
    {
        if (json["refresh"].is_number())
        {
            text.SetRefreshInterval(
                json["refresh"].get<float>()
            );
        }
        else
        {
            spdlog::error(
                "refresh must be a number for text '{}'",
                text.getName()
            );
        }
    }

    // Static text: a string or an array of lines.
    if (json.contains("text"))
    {
        const auto& value = json["text"];

        if (value.is_string())
        {
            text.SetText(value.get<std::string>());
        }
        else if (value.is_array())
        {
            std::vector<std::string> lines;

            for (const auto& line : value)
            {
                if (line.is_string())
                    lines.push_back(line.get<std::string>());
            }

            text.SetText(lines);
        }
        else
        {
            spdlog::error(
                "text must be a string or an array for text '{}'",
                text.getName()
            );
        }
    }

    // Commands whose output is shown (read-only commands only).
    if (json.contains("bind"))
    {
        const auto& value = json["bind"];

        std::vector<std::string> commands;

        if (value.is_string())
        {
            commands.push_back(value.get<std::string>());
        }
        else if (value.is_array())
        {
            for (const auto& command : value)
            {
                if (command.is_string())
                    commands.push_back(command.get<std::string>());
            }
        }
        else
        {
            spdlog::error(
                "bind must be a string or an array for text '{}'",
                text.getName()
            );
        }

        text.SetBinds(commands);
    }

    if (json.contains("layout") && json["layout"].is_object())
    {
        const auto& layout = json["layout"];

        if (layout.contains("horizontal") &&
            layout["horizontal"].is_string())
        {
            const std::string h =
                layout["horizontal"].get<std::string>();

            if (h == "left")
                text.SetHorizontalAlign(HorizontalAlign::Left);

            else if (h == "center")
                text.SetHorizontalAlign(HorizontalAlign::Center);

            else if (h == "right")
                text.SetHorizontalAlign(HorizontalAlign::Right);

            else
                spdlog::error(
                    "Unknown horizontal align '{}' for text '{}'",
                    h,
                    text.getName()
                );
        }

        if (layout.contains("vertical") &&
            layout["vertical"].is_string())
        {
            const std::string v =
                layout["vertical"].get<std::string>();

            if (v == "top")
                text.SetVerticalAlign(VerticalAlign::Top);

            else if (v == "middle")
                text.SetVerticalAlign(VerticalAlign::Middle);

            else if (v == "bottom")
                text.SetVerticalAlign(VerticalAlign::Bottom);

            else
                spdlog::error(
                    "Unknown vertical align '{}' for text '{}'",
                    v,
                    text.getName()
                );
        }
    }
}

void UIElementParser::ApplyInputProperties(UIInput& input, const nlohmann::json& json)
{
    // Enter in the field sends the text as a command line.
    if (json.contains("submitOnEnter"))
    {
        if (json["submitOnEnter"].is_boolean())
        {
            input.SetSubmitOnEnter(
                json["submitOnEnter"].get<bool>()
            );
        }
        else
        {
            spdlog::error(
                "submitOnEnter must be a boolean for input '{}'",
                input.getName()
            );
        }
    }
}
