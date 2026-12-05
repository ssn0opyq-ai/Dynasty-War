#include "UIElementIndex.h"

#include <algorithm>
#include <cctype>

#include "UIElement.h"


namespace
{
    void SetError(std::string* error, std::string text)
    {
        if (error)
            *error = std::move(text);
    }

    bool IsNumber(const std::string& text)
    {
        return !text.empty() &&
            std::all_of(
                text.begin(),
                text.end(),
                [](unsigned char c)
                {
                    return std::isdigit(c) != 0;
                }
            );
    }
}


bool UIElementIndex::Add(
    UIElement* element,
    std::string* error,
    bool* duplicateName)
{
    if (duplicateName)
        *duplicateName = false;

    if (!element)
    {
        SetError(error, "element is null");
        return false;
    }

    const int id = element->getID();

    if (id < 0)
    {
        SetError(
            error,
            "'" + element->getName() + "' has no valid id"
        );

        return false;
    }

    const auto existing = m_ById.find(id);

    if (existing != m_ById.end())
    {
        SetError(
            error,
            "id " + std::to_string(id) + " is used by both '" +
            existing->second->getName() + "' and '" +
            element->getName() + "'"
        );

        return false;
    }

    m_ById.emplace(id, element);

    // Elements without a name are not indexed by name.
    if (!element->getName().empty())
    {
        auto& sameName = m_ByName[element->getName()];

        if (!sameName.empty() && duplicateName)
            *duplicateName = true;

        sameName.push_back(element);
    }

    return true;
}


void UIElementIndex::Clear()
{
    m_ById.clear();
    m_ByName.clear();
}


UIElement* UIElementIndex::GetByID(int id) const
{
    const auto it = m_ById.find(id);

    if (it == m_ById.end())
        return nullptr;

    return it->second;
}


UIElement* UIElementIndex::GetByName(
    const std::string& name) const
{
    const auto it = m_ByName.find(name);

    if (it == m_ByName.end() || it->second.size() != 1)
        return nullptr;

    return it->second.front();
}


UIElement* UIElementIndex::Find(
    const std::string& ref,
    std::string* error) const
{
    if (ref.empty())
    {
        SetError(error, "empty reference");
        return nullptr;
    }

    if (IsNumber(ref))
    {
        if (ref.size() > 9)
        {
            SetError(error, "id '" + ref + "' is too large");
            return nullptr;
        }

        UIElement* element = GetByID(std::stoi(ref));

        if (!element)
            SetError(error, "no element with id " + ref);

        return element;
    }

    const auto it = m_ByName.find(ref);

    if (it == m_ByName.end() || it->second.empty())
    {
        SetError(error, "no element named '" + ref + "'");
        return nullptr;
    }

    if (it->second.size() > 1)
    {
        std::string ids;

        for (const UIElement* element : it->second)
        {
            if (!ids.empty())
                ids += ", ";

            ids += std::to_string(element->getID());
        }

        SetError(
            error,
            "name '" + ref + "' is ambiguous (ids: " + ids +
            "), use an id"
        );

        return nullptr;
    }

    return it->second.front();
}
