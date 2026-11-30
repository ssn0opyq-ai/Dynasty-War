#include "UIRenderer.h"

#include <imgui.h>

#include "elements/UIWindow.h"
#include "elements/UIButton.h"

#include <spdlog/spdlog.h>

UIRenderer::UIRenderer(DataManager& dm)
    : DM(dm)
{
}

void UIRenderer::DrawElement(
    UIElement& element,
    UI& ui)
{
    if (!element.getIsVisible())
        return;

    const auto& position = element.getPosition();

    ImGui::SetCursorPos(
        ImVec2(position.x, position.y)
    );

    if (element.GetType() != std::string("button"))
        return;

    if (!element.getIsActive())
        ImGui::BeginDisabled();

    ImGui::PushID(element.getID());

    if (ImGui::Button(element.getName().c_str()))
    {
        spdlog::info("Button pressed: {}", element.getName());

        HandleButton(element);
    }
    

    ImGui::PopID();

    if (!element.getIsActive())
        ImGui::EndDisabled();
}

void UIRenderer::HandleButton(UIElement& element)
{
    UIButton* button = dynamic_cast<UIButton*>(&element);

    if (!button)
        return;

    for (const auto& action : button->getActionList())
    {
        try
        {
            const auto& oldState = DM.getState(action);

            if (!oldState.is_boolean())
            {
                spdlog::error(
                    "Action state is not boolean: {}",
                    action
                );
                continue;
            }

            bool before = oldState.get<bool>();

            DM.switchState(action);

            bool after = DM.getState(action).get<bool>();

            spdlog::info(
                "Button action: {} | Path: {} | {} -> {}",
                button->getName(),
                action,
                before,
                after
            );
        }
        catch (const std::exception& e)
        {
            spdlog::error(
                "Button action failed: {} | Path: {} | Error: {}",
                button->getName(),
                action,
                e.what()
            );
        }
    }
}

void UIRenderer::DrawPopUp(UIElement& element)
{
    static std::unordered_set<std::string> opened;

    const std::string& name = element.getName();
    const std::string& bind = element.getOpenBind();

    bool state = DM.getState(bind).get<bool>();

    if (state && !opened.contains(name))
    {
        ImGui::OpenPopup(name.c_str());
        opened.insert(name);
    }

    if (!state)
    {
        opened.erase(name);
    }

    if (ImGui::BeginPopup(name.c_str()))
    {
        ImGui::EndPopup();
    }

    if (state && !ImGui::IsPopupOpen(name.c_str()))
    {
        DM.setState(bind, false);
    }
}

void UIRenderer::DrawWindow(
    UI& ui,
    UIWindow& window)
{
    if (!window.isOpen())
        return;

    ImGui::SetNextWindowPos(
        ImVec2(
            window.getPosition().x,
            window.getPosition().y
        ),
        ImGuiCond_Once
    );

    ImGui::SetNextWindowSize(
        ImVec2(
            window.getSize().x,
            window.getSize().y
        ),
        ImGuiCond_Once
    );

    const sf::Color& color = window.getColor();

    ImGui::PushStyleColor(
        ImGuiCol_WindowBg,
        ImVec4(
            color.r / 255.f,
            color.g / 255.f,
            color.b / 255.f,
            color.a / 255.f
        )
    );

    bool open = window.isOpen();

    ImGui::Begin(
        window.getName().c_str(),
        &open,
        window.getWindowFlags()
    );

    for (auto& [name, element] : ui.GetElements())
    {
        if (!element)
            continue;

        if (element->getParentID() != window.getID())
            continue;

        DrawElement(*element, ui);
    }

    ImGui::End();

    ImGui::PopStyleColor();

    window.setOpen(open);
}

void UIRenderer::DrawAll(UI& ui)
{
    for (auto& [name, element] : ui.GetElements())
    {
        if (!element)
            continue;

        UIWindow* window =
            dynamic_cast<UIWindow*>(element.get());

        if (window)
            DrawWindow(ui, *window);

        UIPopUp* pop =
            dynamic_cast<UIPopUp*>(element.get());

        if (pop)
            DrawPopUp(*pop);
    }
}