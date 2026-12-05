#pragma once

#include <nlohmann/json.hpp>

class UIElement;
class UIButton;
class UIText;
class UIInput;

class UIElementParser  
{
public:

    static void ApplyBaseProperties(UIElement& element, const nlohmann::json& json);

    static void ApplyButtonActions(UIButton& button, const nlohmann::json& json);

    // type "text": fontSize, color, layout.horizontal / layout.vertical,
    // text, bind, refresh, autoscroll.
    static void ApplyTextProperties(UIText& text, const nlohmann::json& json);

    // type "input": submitOnEnter.
    static void ApplyInputProperties(UIInput& input, const nlohmann::json& json);

};