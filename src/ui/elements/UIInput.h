#pragma once

#include "../UIElement.h"

#include <imgui.h>

class UIInput : public UIElement 
{
public:
    UIInput() = default;

    ~UIInput() override = default;

    const char* GetType() const override;

    std::string& GetText();

    const std::vector<std::string>& GetHistory() const;

    
    void SetText(const std::string& input);

    void ClearText();

    // Enter in the field sends the text as a command line.
    void SetSubmitOnEnter(bool submit);

    bool GetSubmitOnEnter() const;

private:

    std::string m_text;

    std::vector<std::string> m_text_history;

    bool m_SubmitOnEnter = false;

};