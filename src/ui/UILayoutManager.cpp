#include "UILayoutManager.h"

#include <spdlog/spdlog.h>

#include "UIElement.h"

void UILayoutManager::Resolve(
    UI& ui)
{
    for (auto& [name, sourcePtr] :
        ui.GetElements())
    {
        if (!sourcePtr)
        {
            continue;
        }

        UIElement& source =
            *sourcePtr;

        if (source.getAttachTo().empty())
        {
            continue;
        }

        UIElement* target =
            ui.GetElement(
                source.getAttachTo()
            );

        if (!target)
        {
            spdlog::warn(
                "Attach target '{}' not found for '{}'",
                source.getAttachTo(),
                source.getName()
            );

            continue;
        }

        const std::string& side =
            source.getSide();

        if (side == "Right")
        {
            AttachRight(
                source,
                *target
            );
        }
        else if (side == "Left")
        {
            AttachLeft(
                source,
                *target
            );
        }
        else if (side == "Top")
        {
            AttachTop(
                source,
                *target
            );
        }
        else if (side == "Bottom")
        {
            AttachBottom(
                source,
                *target
            );
        }
    }
}

void UILayoutManager::AttachRight(
    UIElement& source,
    const UIElement& target)
{
    source.setPosition(
        sf::Vector2f(
            target.getPosition().x +
            target.getSize().x +
            source.getPaddingLeft(),

            target.getPosition().y +
            source.getPaddingTop()
        )
    );
}

void UILayoutManager::AttachLeft(
    UIElement& source,
    const UIElement& target)
{
    source.setPosition(
        sf::Vector2f(
            target.getPosition().x -
            source.getSize().x -
            source.getPaddingRight(),

            target.getPosition().y +
            source.getPaddingTop()
        )
    );
}

void UILayoutManager::AttachTop(
    UIElement& source,
    const UIElement& target)
{
    source.setPosition(
        sf::Vector2f(
            target.getPosition().x +
            source.getPaddingLeft(),

            target.getPosition().y -
            source.getSize().y -
            source.getPaddingBottom()
        )
    );
}

void UILayoutManager::AttachBottom(
    UIElement& source,
    const UIElement& target)
{
    source.setPosition(
        sf::Vector2f(
            target.getPosition().x +
            source.getPaddingLeft(),

            target.getPosition().y +
            target.getSize().y +
            source.getPaddingTop()
        )
    );
}