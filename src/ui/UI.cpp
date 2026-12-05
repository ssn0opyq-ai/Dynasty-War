#include "UI.h"

#include <utility>

#include <spdlog/spdlog.h>

#include "../core/DataManager.h"


bool UI::Load(
    DataManager& dataManager)
{
    try
    {
        Clear();

        m_BlockTypes =
            dataManager.GetUIDataManager().GetUITypesList();

        if (m_BlockTypes.empty())
        {
            spdlog::error(
                "UI: no block types registered. "
                "Is UIElementsList loaded before the UI configs?"
            );

            return false;
        }

        const auto& configs =
            dataManager.GetUIDataManager().GetConfigs();

        for (const auto& config : configs)
        {
            if (!config.is_object())
            {
                spdlog::error(
                    "UI config root must be an object"
                );

                Clear();
                return false;
            }

            // The file root is a node whose children are
            // the top-level blocks (parent = -1).
            if (!LoadChildren(config, -1))
            {
                Clear();
                return false;
            }
        }

        // Targets may live in another file, so this waits
        // until everything is loaded.
        ResolveReferences();

        spdlog::info(
            "UI loaded successfully. Elements count: {}",
            m_Elements.size()
        );

        return true;
    }
    catch (const std::exception& e)
    {
        Clear();

        spdlog::error(
            "Failed to load UI: {}",
            e.what()
        );

        return false;
    }
}


bool UI::LoadChildren(
    const nlohmann::json& parent,
    int parentId)
{
    // Only registered block names are treated as nodes.
    // position / color / layout / padding are never visited.
    for (const auto& block : m_BlockTypes)
    {
        const auto it = parent.find(block);

        if (it == parent.end())
            continue;

        if (!it->is_array())
        {
            spdlog::error(
                "UI config: '{}' must be an array",
                block
            );

            return false;
        }

        for (const auto& node : *it)
        {
            if (!LoadNode(node, block, parentId))
                return false;
        }
    }

    return true;
}


bool UI::LoadNode(
    const nlohmann::json& node,
    const std::string& block,
    int parentId)
{
    if (!node.is_object())
    {
        spdlog::error(
            "Invalid '{}' configuration: object expected",
            block
        );

        return false;
    }

    // Block name is the type, except 'widget':
    // it is only a slot, the real type is in the "type" field.
    std::string type = block;

    if (block == "widget")
    {
        if (!node.contains("type") || !node["type"].is_string())
        {
            spdlog::warn(
                "UI: widget without a valid 'type' was skipped"
            );

            return true;
        }

        if (parentId < 0)
        {
            spdlog::error(
                "UI: widget must be placed inside a container"
            );

            return false;
        }

        type = node["type"].get<std::string>();
    }

    UIElement* element = AddElement(
        m_ElementFactory.Create(type, node, parentId),
        parentId
    );

    if (!element)
        return false;

    return LoadChildren(node, element->getID());
}


UIElement* UI::AddElement(
    std::unique_ptr<UIElement> element,
    int parentId)
{
    if (!element)
        return nullptr;

    std::string error;
    bool duplicateName = false;

    // Children are linked by ID, so every element needs a valid
    // and unique one (IDs are assigned before the UI is loaded).
    if (!m_Index.Add(element.get(), &error, &duplicateName))
    {
        spdlog::error(
            "UI: element rejected: {}",
            error
        );

        return nullptr;
    }

    if (duplicateName)
    {
        spdlog::warn(
            "UI: several elements are named '{}'. "
            "Refer to them by id.",
            element->getName()
        );
    }

    UIElement* raw = element.get();

    spdlog::info(
        "Loaded UI element: {} | Type: {} | ID: {} | Parent: {}",
        raw->getName(),
        raw->GetType(),
        raw->getID(),
        parentId
    );

    m_Elements.push_back(std::move(element));

    if (parentId < 0)
        m_Roots.push_back(raw);
    else
        m_Children[parentId].push_back(raw);

    return raw;
}


void UI::ResolveReferences()
{
    for (const auto& element : m_Elements)
    {
        const std::string& attach = element->getAttachTo();

        if (attach.empty())
            continue;

        std::string error;

        const UIElement* target = m_Index.Find(attach, &error);

        if (!target)
        {
            // Not fatal: the element is just not positioned by layout.
            spdlog::error(
                "UI element '{}' (id {}): attach target: {}",
                element->getName(),
                element->getID(),
                error
            );

            continue;
        }

        element->setAttachToID(target->getID());
    }
}


void UI::Clear()
{
    m_Roots.clear();
    m_Children.clear();
    m_Index.Clear();
    m_Elements.clear();
}


// Element accessors

UIElement* UI::GetElementByID(
    int id)
{
    return m_Index.GetByID(id);
}


const UIElement* UI::GetElementByID(
    int id) const
{
    return m_Index.GetByID(id);
}


UIElement* UI::FindByRef(
    const std::string& ref,
    std::string* error)
{
    return m_Index.Find(ref, error);
}


const UIElement* UI::FindByRef(
    const std::string& ref,
    std::string* error) const
{
    return m_Index.Find(ref, error);
}


UIElement* UI::GetElement(
    const std::string& name)
{
    return m_Index.GetByName(name);
}


const UIElement* UI::GetElement(
    const std::string& name) const
{
    return m_Index.GetByName(name);
}


bool UI::HasElement(
    const std::string& name) const
{
    return m_Index.GetByName(name) != nullptr;
}


UI::ElementList& UI::GetElements()
{
    return m_Elements;
}


const UI::ElementList& UI::GetElements() const
{
    return m_Elements;
}


const std::vector<UIElement*>& UI::GetRoots() const
{
    return m_Roots;
}


const std::vector<UIElement*>& UI::GetChildren(
    int parentId) const
{
    static const std::vector<UIElement*> empty;

    const auto it = m_Children.find(parentId);

    if (it == m_Children.end())
        return empty;

    return it->second;
}
