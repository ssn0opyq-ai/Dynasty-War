#include "UIText.h"

namespace
{
    std::vector<std::string> SplitLines(const std::string& text)
    {
        std::vector<std::string> lines;

        std::string current;

        for (const char c : text)
        {
            if (c == '\n')
            {
                lines.push_back(current);
                current.clear();
            }
            else if (c != '\r')
            {
                current += c;
            }
        }

        // The last line, also for a text without any '\n'.
        lines.push_back(current);

        return lines;
    }
}

UIText::UIText()
{
    m_Size = -1; 
    m_HAlign = HorizontalAlign::Left;
    m_VAlign = VerticalAlign::Top;
}

const char* UIText::GetType() const
{
    return "text";
}

void UIText::SetSize(int newSize)
{
    m_Size = newSize;
}

const int& UIText::GetSize() const
{
    return m_Size;
}

HorizontalAlign UIText::GetHorizontalAlign() const
{
    return m_HAlign;
}

VerticalAlign UIText::GetVerticalAlign() const
{
    return m_VAlign;
}

void UIText::SetHorizontalAlign(const HorizontalAlign& HAlign)
{
    m_HAlign = HAlign;
}

void UIText::SetVerticalAlign(const VerticalAlign& VAlign)
{
    m_VAlign = VAlign;
}

void UIText::SetText(const std::vector<std::string>& newText)
{
    m_text = newText;
}

void UIText::SetText(const std::string& newText)
{
    m_text = SplitLines(newText);
}

void UIText::AddString(const std::string& string)
{
    m_text.push_back(string);
}

const std::vector<std::string>& UIText::GetText() const
{
    return m_text;
}

void UIText::ClearText()
{
    m_text.clear();
}

void UIText::SetBinds(const std::vector<std::string>& commands)
{
    m_Binds = commands;
}

const std::vector<std::string>& UIText::GetBinds() const
{
    return m_Binds;
}

bool UIText::HasBinds() const
{
    return !m_Binds.empty();
}

void UIText::SetRefreshInterval(float seconds)
{
    m_RefreshInterval = seconds < 0.0f ? 0.0f : seconds;
}

float UIText::GetRefreshInterval() const
{
    return m_RefreshInterval;
}

bool UIText::NeedsRefresh(double now) const
{
    if (m_Binds.empty())
        return false;

    if (m_RefreshInterval <= 0.0f || m_LastRefresh < 0.0)
        return true;

    return now - m_LastRefresh >= m_RefreshInterval;
}

void UIText::MarkRefreshed(double now)
{
    m_LastRefresh = now;
}

bool UIText::SetBoundText(const std::string& text)
{
    if (m_HasBoundText && text == m_BoundText)
        return false;

    m_BoundText = text;
    m_HasBoundText = true;

    m_text = SplitLines(text);

    return true;
}

void UIText::SetAutoScroll(bool autoScroll)
{
    m_AutoScroll = autoScroll;
}

bool UIText::GetAutoScroll() const
{
    return m_AutoScroll;
}

void UIText::SetUseColor(bool useColor)
{
    m_UseColor = useColor;
}

bool UIText::GetUseColor() const
{
    return m_UseColor;
}
