#pragma once

#include "../UIElement.h"

#include <imgui.h>

class UIButton : public UIElement
{
public:
	UIButton() = default;

    ~UIButton() override = default;

    const char* GetType() const override;

    const std::vector<std::string>& getActionList() const;

    void addAction(const std::string& action);

    void addActionList(const std::vector<std::string>& actionList);
private:

    std::vector<std::string> actionList; //Pathes to States
};
