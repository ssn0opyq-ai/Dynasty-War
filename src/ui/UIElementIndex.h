#pragma once

#include <string>
#include <unordered_map>
#include <vector>

class UIElement;

// Lookup tables of the UI.
//
// By ID: O(1), used every frame (layout, rendering).
// By name: only for configs and commands. Names do not have to be unique.
class UIElementIndex
{
public:

    // Returns false if the ID is invalid or already used (see 'error').
    // 'duplicateName' tells that another element has the same name.
    bool Add(
        UIElement* element,
        std::string* error = nullptr,
        bool* duplicateName = nullptr
    );

    void Clear();

    UIElement* GetByID(int id) const;

    // nullptr if there is no such name or several elements share it.
    UIElement* GetByName(const std::string& name) const;

    // A reference from a config or a command:
    // digits only = ID, anything else = a unique name.
    UIElement* Find(
        const std::string& ref,
        std::string* error = nullptr
    ) const;

private:

    std::unordered_map<int, UIElement*> m_ById;

    std::unordered_map<std::string, std::vector<UIElement*>> m_ByName;
};
