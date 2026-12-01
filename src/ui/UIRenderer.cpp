
#include "UIRenderer.h"

#include "UI.h"
#include "UIElement.h"
#include "UILogic.h"

#include "elements/UIWindow.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"

#include <imgui.h>


UIRenderer::UIRenderer(UILogic& logic)
    : m_Logic(logic)
{
}


void UIRenderer::DrawElement(
    UIElement& element)
{
    if (!element.getIsVisible())
        return;

    const auto& position = element.getPosition();

    ImGui::SetCursorPos(
        ImVec2(position.x, position.y)
    );

    if (std::string_view(element.GetType()) != "button")
        return;

    if (!element.getIsActive())
        ImGui::BeginDisabled();

    ImGui::PushID(element.getID());

    if (ImGui::Button(element.getName().c_str()))
        m_Logic.HandleButton(element);

    ImGui::PopID();

    if (!element.getIsActive())
        ImGui::EndDisabled();
}


void UIRenderer::DrawPopUp(
    UIPopUp& popup)
{
    const std::string& name = popup.getName();

    const bool requested =
        m_Logic.IsPopupRequested(popup);

    if (requested && !m_OpenedPopups.contains(name))
    {
        ImGui::OpenPopup(name.c_str());
        m_OpenedPopups.insert(name);
    }

    if (!requested)
        m_OpenedPopups.erase(name);

    if (ImGui::BeginPopup(name.c_str()))
    {
        ImGui::EndPopup();
    }

    if (requested && !ImGui::IsPopupOpen(name.c_str()))
        m_Logic.ClosePopup(popup);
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

        DrawElement(*element);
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

        if (auto* window =
            dynamic_cast<UIWindow*>(element.get()))
        {
            DrawWindow(ui, *window);
            continue;
        }

        if (auto* popup =
            dynamic_cast<UIPopUp*>(element.get()))
        {
            DrawPopUp(*popup);
        }
    }
}
