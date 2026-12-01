#pragma once

#include <nlohmann/json.hpp>

class UIElement;
class UIButton;

class UIElementParser
{
public:

    static void ApplyBaseProperties(UIElement& element, const nlohmann::json& json);

    static void ApplyButtonActions(UIButton& button, const nlohmann::json& json);
};