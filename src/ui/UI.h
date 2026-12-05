#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "UIElement.h"
#include "UIElementFactory.h"
#include "UIElementIndex.h"

class DataManager;

class UI
{
public:

    using ElementList =
        std::vector<std::unique_ptr<UIElement>>;

public:

    bool Load(
        DataManager& dataManager
    );

public:

    // By ID: O(1). Use this in everything that runs every frame.
    UIElement* GetElementByID(
        int id
    );

    const UIElement* GetElementByID(
        int id
    ) const;

    // By a reference from a config or a command:
    // digits only = ID, anything else = a unique name.
    // On failure returns nullptr and fills 'error'.
    UIElement* FindByRef(
        const std::string& ref,
        std::string* error = nullptr
    );

    const UIElement* FindByRef(
        const std::string& ref,
        std::string* error = nullptr
    ) const;

    // By name: nullptr if there is no such name or it is not unique.
    // Names are for people, prefer IDs in code.
    UIElement* GetElement(
        const std::string& name
    );

    const UIElement* GetElement(
        const std::string& name
    ) const;

    bool HasElement(
        const std::string& name
    ) const;

    // All elements in loading order.
    ElementList& GetElements();

    const ElementList& GetElements() const;

public:

    // Top-level elements (windows, popups) in loading order.
    const std::vector<UIElement*>& GetRoots() const;

    // Children of the element with this ID, in loading order.
    const std::vector<UIElement*>& GetChildren(
        int parentId
    ) const;

private:

    // Loads every registered block (UIElementsList) found directly
    // inside 'parent'. The root of a config file is such a parent too.
    bool LoadChildren(
        const nlohmann::json& parent,
        int parentId
    );

    // Creates one element, then loads its children recursively.
    bool LoadNode(
        const nlohmann::json& node,
        const std::string& block,
        int parentId
    );

    UIElement* AddElement(
        std::unique_ptr<UIElement> element,
        int parentId
    );

    // Turns "attach" references (a name or an ID written in a config)
    // into element IDs, once, after everything is loaded.
    void ResolveReferences();

    void Clear();

private:

    UIElementFactory m_ElementFactory;

    // Registered block names (window, widget, popUp, ...).
    std::vector<std::string> m_BlockTypes;

    // Owns the elements.
    ElementList m_Elements;

    UIElementIndex m_Index;

    std::vector<UIElement*> m_Roots;

    std::unordered_map<int, std::vector<UIElement*>> m_Children;
};
