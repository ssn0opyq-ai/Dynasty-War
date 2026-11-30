#include "UI.h"

#include <spdlog/spdlog.h>

#include "../parsers/ImGuiFlagParser.h"

bool UI::Load(
    const DataManager& dataManager)
{
    try
    {
        m_Elements.clear();

        const auto& configs =
            dataManager.getUIConfigList();

        for (const auto& config : configs)
        {
            LoadConfig(config);
        }

        spdlog::info(
            "UI loaded successfully. Elements count: {}",
            m_Elements.size()
        );

        return true;
    }
    catch (const std::exception& e)
    {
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
    if (config.contains("popUp"))
    {
        if (!config["popUp"].is_array())
        {
            spdlog::error("'popUp' must be an array");
        }
        else
        {
            for (const auto& jsonPopUp : config["popUp"])
            {
                createPopUp(jsonPopUp);
            }
        }
    }

    if (config.contains("window"))
    {
        for (const auto& jsonWindow :
            config["window"])
        {
            CreateWindow(
                jsonWindow
            );
            if (jsonWindow.contains("widget")) {
                if (!jsonWindow["widget"].is_array())
                {
                    spdlog::error("'widget' must be array");
                }
                else
                {
                    for (const auto& wConf : jsonWindow["widget"])
                    {
                        if (!wConf.contains("type"))
                            continue;

                        if (wConf["type"].get<std::string>() == "button")
                            createButton(
                                jsonWindow["id"].get<int>(),
                                wConf
                            );
                    }
                }
            }
        }
    }
    return true;
}

void UI::CreateWindow(
    const nlohmann::json& jsonWindow)
{
    auto window =
        std::make_unique<UIWindow>();

    ApplyBaseProperties(
        *window,
        jsonWindow
    );

    const std::string name =
        window->getName();

    m_Elements.emplace(
        name,
        std::move(window)
    );

    spdlog::info(
        "Loaded UIWindow: {}",
        name
    );
}

void UI::createButton(const int& parentId,const nlohmann::json& config)
{

    auto button =
        std::make_unique<UIButton>();

    ApplyBaseProperties(
        *button,
        config
    );
    ApplyButtonActions(*button, config);

    button->setParentID(parentId);

    const std::string name =
        button->getName();

    m_Elements.emplace(
        name,
        std::move(button)
    );

    spdlog::info("Loaded UIButton: {}, parent ID: {}",
        name, 
        parentId
    );
}

void UI::ApplyButtonActions(
    UIButton& button,
    const nlohmann::json& json)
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

        actions.push_back(action.get<std::string>());
    }

    button.addActionList(actions);
}


void UI::createPopUp(const nlohmann::json& jpop)
{
    auto popUp =
        std::make_unique<UIPopUp>();

    ApplyBaseProperties(
        *popUp,
        jpop
    );

    const std::string name =
        popUp->getName();

    m_Elements.emplace(
        name,
        std::move(popUp)
    );

    spdlog::info(
        "Loaded UIPopUp: {}",
        name
    );
}


void UI::ApplyBaseProperties(
    UIElement& element,
    const nlohmann::json& json)
{
    if (json.contains("id")) {
        int id = json["id"].get<int>();
        if (id == -1)
            spdlog::error("Unexpected error: invalid ID (-1) for UI element '{}'", element.getName());
            element.setID(
                id
        );
    }

    if (json.contains("name"))
    {
        element.setName(
            json["name"]
            .get<std::string>()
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

                if (bind.empty() || bind.front() != '/')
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

        if (!open.is_boolean() && !open.is_object())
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
            json["visible"]
            .get<bool>()
        );
    }
    if (json.contains("position"))
    {
        element.setPosition(
            {
                json["position"]["x"]
                    .get<float>(),

                json["position"]["y"]
                    .get<float>()
            }
        );
    }

    if (json.contains("size"))
    {
        element.setSize(
            {
                json["size"]["x"]
                    .get<float>(),

                json["size"]["y"]
                    .get<float>()
            }
        );
    }

    if (json.contains("flags"))
    {
        UIWindow* window =
            dynamic_cast<UIWindow*>(
                &element
                );

        if (window)
        {
            window->setWindowFlags(
                ImGuiFlagParser::
                ParseWindowFlags(
                    json["flags"]
                )
            );
        }
    }

    if (json.contains("color"))
    {
        element.setColor(
            sf::Color(
                json["color"]["r"]
                .get<uint8_t>(),

                json["color"]["g"]
                .get<uint8_t>(),

                json["color"]["b"]
                .get<uint8_t>(),

                json["color"]["a"]
                .get<uint8_t>()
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
                layout["attach"]
                .get<std::string>()
            );
        }

        if (layout.contains("side"))
        {
            element.setSide(
                layout["side"]
                .get<std::string>()
            );
        }

        if (layout.contains("padding"))
        {
            const auto& padding =
                layout["padding"];

            if (padding.contains("left"))
            {
                element.setPaddingLeft(
                    padding["left"]
                    .get<float>()
                );
            }

            if (padding.contains("right"))
            {
                element.setPaddingRight(
                    padding["right"]
                    .get<float>()
                );
            }

            if (padding.contains("top"))
            {
                element.setPaddingTop(
                    padding["top"]
                    .get<float>()
                );
            }

            if (padding.contains("bottom"))
            {
                element.setPaddingBottom(
                    padding["bottom"]
                    .get<float>()
                );
            }
        }
    }
}


UIElement* UI::GetElement(
    const std::string& name)
{
    auto it =
        m_Elements.find(name);

    if (it == m_Elements.end())
    {
        return nullptr;
    }

    return it->second.get();
}

const UIElement* UI::GetElement(
    const std::string& name) const
{
    auto it =
        m_Elements.find(name);

    if (it == m_Elements.end())
    {
        return nullptr;
    }

    return it->second.get();
}

bool UI::HasElement(
    const std::string& name) const
{
    return
        m_Elements.find(name)
        != m_Elements.end();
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