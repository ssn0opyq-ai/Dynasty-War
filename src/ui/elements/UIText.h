#pragma once

#include <string>
#include <vector>

#include "../UIElement.h"

enum class VerticalAlign
{
	Top,
	Middle,
	Bottom
};

enum class HorizontalAlign
{
	Left,
	Center,
	Right
};

class UIText : public UIElement
{
public:

	UIText();

	~UIText() override = default;

	const char* GetType() const override;

	// Font size in pixels. -1 = the default size.
	void SetSize(int newSize);

	const int& GetSize() const;

	HorizontalAlign GetHorizontalAlign() const;
	VerticalAlign GetVerticalAlign() const;

	void SetHorizontalAlign(const HorizontalAlign& HAlign);

	void SetVerticalAlign(const VerticalAlign& VAlign);

	void SetText(const std::vector<std::string>& newText);

	// '\n' starts a new line.
	void SetText(const std::string& newText);

	void AddString(const std::string& string);

	const std::vector<std::string>& GetText() const;

	void ClearText();

	// ---- Binding -------------------------------------------------------
	// The text is the output of these commands (read-only commands only),
	// for example "console.get.out" or "state.value /states/app/console".

	void SetBinds(const std::vector<std::string>& commands);

	const std::vector<std::string>& GetBinds() const;

	bool HasBinds() const;

	// Seconds between two updates of a bound text. 0 = every frame.
	void SetRefreshInterval(float seconds);

	float GetRefreshInterval() const;

	bool NeedsRefresh(double now) const;

	void MarkRefreshed(double now);

	// Takes the output of the bound commands. The lines are rebuilt
	// only if the text changed. Returns true if it did.
	bool SetBoundText(const std::string& text);

	// Scroll to the last line after drawing (for logs).
	void SetAutoScroll(bool autoScroll);

	bool GetAutoScroll() const;

	// False: the default text color of ImGui is used.
	void SetUseColor(bool useColor);

	bool GetUseColor() const;

private:

	int m_Size;

	HorizontalAlign m_HAlign;
	VerticalAlign m_VAlign;

	std::vector<std::string> m_text;

	std::vector<std::string> m_Binds;

	float m_RefreshInterval = 0.1f;

	double m_LastRefresh = -1.0;

	std::string m_BoundText;

	bool m_HasBoundText = false;

	bool m_AutoScroll = false;

	bool m_UseColor = false;
};
