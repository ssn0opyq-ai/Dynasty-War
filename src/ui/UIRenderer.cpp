#include "UIRenderer.h"

#include "UI.h"
#include "UIElement.h"
#include "UILogic.h"

#include "elements/UIWindow.h"
#include "elements/UIButton.h"
#include "elements/UIPopUp.h"
#include "elements/UIText.h"
#include "elements/UIInput.h"

#include <cfloat>
#include <string>
#include <string_view>

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>


namespace
{
    // ImGui identifies windows and popups by their title, so two
    // elements with the same name would merge into one. The part after
    // "##" is not shown, it only makes the label unique.
    std::string MakeLabel(const UIElement& element)
    {
        return element.getName() + "##" +
            std::to_string(element.getID());
    }
}


UIRenderer::UIRenderer(UILogic& logic)
    : m_Logic(logic)
{
}


void UIRenderer::DrawAll(UI& ui)
{
    // Roots keep loading order, so drawing order is stable.
    for (UIElement* root : ui.GetRoots())
    {
        if (root)
            DrawNode(ui, *root);
    }
}


bool UIRenderer::DrawNode(
    UI& ui,
    UIElement& element)
{
    if (auto* window = dynamic_cast<UIWindow*>(&element))
    {
        DrawWindow(ui, *window);
        return false;
    }

    if (auto* popup = dynamic_cast<UIPopUp*>(&element))
    {
        DrawPopUp(ui, *popup);
        return false;
    }

    return DrawWidget(element);
}


bool UIRenderer::DrawChildren(
    UI& ui,
    const UIElement& parent)
{
    bool clicked = false;

    for (UIElement* child : ui.GetChildren(parent.getID()))
    {
        if (child && DrawNode(ui, *child))
            clicked = true;
    }

    return clicked;
}


bool UIRenderer::DrawWidget(
    UIElement& element)
{
    if (!element.getIsVisible())
        return false;

    const std::string_view type = element.GetType();

    if (type == "text")
    {
        if (auto* text = dynamic_cast<UIText*>(&element))
            DrawTextElement(*text);

        return false;
    }

    const auto& position = element.getPosition();

    ImGui::SetCursorPos(
        ImVec2(position.x, position.y)
    );

    if (type == "input")
    {
        if (auto* input = dynamic_cast<UIInput*>(&element))
            DrawInput(*input);

        return false;
    }

    if (type != "button")
        return false;

    if (!element.getIsActive())
        ImGui::BeginDisabled();

    ImGui::PushID(element.getID());

    const bool clicked =
        ImGui::Button(element.getName().c_str());

    if (clicked)
        m_Logic.HandleButton(element);

    ImGui::PopID();

    if (!element.getIsActive())
        ImGui::EndDisabled();

    return clicked;
}


void UIRenderer::DrawTextElement(
    UIText& text)
{
    // Runs the bound commands (not every frame, see "refresh").
    m_Logic.UpdateText(text, ImGui::GetTime());

    const auto& position = text.getPosition();

    // Without a position the text flows naturally inside the window.
    if (position.x != 0.0f || position.y != 0.0f)
    {
        ImGui::SetCursorPos(
            ImVec2(position.x, position.y)
        );
    }

    const bool useColor = text.GetUseColor();

    if (useColor)
    {
        const sf::Color& color = text.getColor();

        ImGui::PushStyleColor(
            ImGuiCol_Text,
            ImVec4(
                color.r / 255.f,
                color.g / 255.f,
                color.b / 255.f,
                color.a / 255.f
            )
        );
    }

    const int fontSize = text.GetSize();

    const bool resize = fontSize > 0;

    // The only line that depends on the ImGui version.
#if IMGUI_VERSION_NUM >= 19200
    if (resize)
        ImGui::PushFont(nullptr, static_cast<float>(fontSize));
#else
    if (resize)
    {
        ImGui::SetWindowFontScale(
            static_cast<float>(fontSize) /
            ImGui::GetFont()->FontSize
        );
    }
#endif

    const auto& lines = text.GetText();

    const ImVec2 available = ImGui::GetContentRegionAvail();

    // Vertical alignment: move the whole block down.
    if (text.GetVerticalAlign() != VerticalAlign::Top)
    {
        const float height =
            ImGui::GetTextLineHeightWithSpacing() *
            static_cast<float>(lines.size());

        const float freeSpace = available.y - height;

        if (freeSpace > 0.0f)
        {
            const float offset =
                text.GetVerticalAlign() == VerticalAlign::Middle
                ? freeSpace * 0.5f
                : freeSpace;

            ImGui::SetCursorPosY(
                ImGui::GetCursorPosY() + offset
            );
        }
    }

    for (const std::string& line : lines)
    {
        // Horizontal alignment: move every line on its own.
        if (text.GetHorizontalAlign() != HorizontalAlign::Left)
        {
            const float freeSpace =
                available.x - ImGui::CalcTextSize(line.c_str()).x;

            if (freeSpace > 0.0f)
            {
                const float offset =
                    text.GetHorizontalAlign() == HorizontalAlign::Center
                    ? freeSpace * 0.5f
                    : freeSpace;

                ImGui::SetCursorPosX(
                    ImGui::GetCursorPosX() + offset
                );
            }
        }

        // An empty line still needs its height.
        ImGui::TextUnformatted(
            line.empty() ? " " : line.c_str()
        );
    }

    if (text.GetAutoScroll())
        ImGui::SetScrollHereY(1.0f);

#if IMGUI_VERSION_NUM >= 19200
    if (resize)
        ImGui::PopFont();
#else
    if (resize)
        ImGui::SetWindowFontScale(1.0f);
#endif

    if (useColor)
        ImGui::PopStyleColor();
}


void UIRenderer::DrawInput(
    UIInput& input)
{
    const std::string label =
        "##" + std::to_string(input.getID());

    // The size of the element is the width of the field;
    // without it the field fills the rest of the window.
    if (input.getSize().x > 0.0f)
        ImGui::SetNextItemWidth(input.getSize().x);
    else
        ImGui::SetNextItemWidth(-FLT_MIN);

    ImGuiInputTextFlags flags = ImGuiInputTextFlags_None;

    if (input.GetSubmitOnEnter())
        flags |= ImGuiInputTextFlags_EnterReturnsTrue;

    const bool entered = ImGui::InputText(
        label.c_str(),
        &input.GetText(),
        flags
    );

    if (entered && input.GetSubmitOnEnter())
    {
        m_Logic.SubmitInput(input);

        // Keep typing after Enter.
        ImGui::SetKeyboardFocusHere(-1);
    }
}


void UIRenderer::DrawChildWindow(
    UI& ui,
    UIWindow& window)
{
    const sf::Color& color =
        window.getColor();

    ImGui::PushStyleColor(
        ImGuiCol_ChildBg,
        ImVec4(
            color.r / 255.f,
            color.g / 255.f,
            color.b / 255.f,
            color.a / 255.f
        )
    );

    ImGui::SetCursorPos(
        ImVec2(
            window.getPosition().x,
            window.getPosition().y
        )
    );

    const std::string label = MakeLabel(window);

    ImGui::BeginChild(
        label.c_str(),
        ImVec2(
            window.getSize().x,
            window.getSize().y
        ),
        ImGuiChildFlags_None,
        window.getWindowFlags()
    );

    DrawChildren(
        ui,
        window
    );

    ImGui::EndChild();

    ImGui::PopStyleColor();
}


void UIRenderer::DrawPopUp(
    UI& ui,
    UIPopUp& popup)
{
    const std::string label = MakeLabel(popup);

    const int id = popup.getID();

    const bool requested =
        m_Logic.IsPopupRequested(popup);

    if (requested && !m_OpenedPopups.contains(id))
    {
        ImGui::OpenPopup(label.c_str());
        m_OpenedPopups.insert(id);
    }

    if (!requested)
        m_OpenedPopups.erase(id);

    if (ImGui::BeginPopup(label.c_str()))
    {
        if (requested)
        {
            // Like any menu: choosing an item closes the popup.
            if (DrawChildren(ui, popup))
                ImGui::CloseCurrentPopup();
        }
        else
        {
            // State was switched off.
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }

    // ImGui closed the popup itself (click outside, Esc, item chosen):
    // sync it back to the State.
    if (requested && !ImGui::IsPopupOpen(label.c_str()))
        m_Logic.ClosePopup(popup);
}


void UIRenderer::DrawWindow(
    UI& ui,
    UIWindow& window)
{
    if (window.getParentID() != -1)
    {
        DrawChildWindow(
            ui,
            window
        );

        return;
    }

    // The only source of truth: the open bind State,
    // or the window's own Open flag when it has no bind.
    if (!m_Logic.IsOpenRequested(window))
        return;

    // A window attached by layout follows its target every frame.
    // A free window is placed once and then belongs to the user.
    const ImGuiCond positionCondition =
        window.getAttachTo().empty()
        ? ImGuiCond_Once
        : ImGuiCond_Always;

    ImGui::SetNextWindowPos(
        ImVec2(
            window.getPosition().x,
            window.getPosition().y
        ),
        positionCondition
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

    bool open = true;

    const std::string label = MakeLabel(window);

    ImGui::Begin(
        label.c_str(),
        &open,
        window.getWindowFlags()
    );

    DrawChildren(ui, window);

    ImGui::End();

    ImGui::PopStyleColor();

    // The close button (X) of the title bar: write it back,
    // otherwise a bound window would reappear next frame.
    if (!open)
        m_Logic.SetOpen(window, false);
}
