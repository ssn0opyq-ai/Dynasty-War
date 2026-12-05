#include "UIInput.h"

#include <misc/cpp/imgui_stdlib.h>

#include "spdlog/spdlog.h"

const char* UIInput::GetType() const
{
	return "input";
}

std::string& UIInput::GetText()
{
	return m_text;
}

const std::vector<std::string>& UIInput::GetHistory() const
{
	return m_text_history;
}

void UIInput::SetText(const std::string& input)
{
	m_text = input;
}

void UIInput::ClearText()
{
	m_text.clear();
}

void UIInput::SetSubmitOnEnter(bool submit)
{
	m_SubmitOnEnter = submit;
}

bool UIInput::GetSubmitOnEnter() const
{
	return m_SubmitOnEnter;
}
