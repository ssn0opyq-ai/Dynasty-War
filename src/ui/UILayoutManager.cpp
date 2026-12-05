#include "UILayoutManager.h"

#include <algorithm>
#include <string>
#include <unordered_set>

#include <spdlog/spdlog.h>

#include "UIElement.h"

void UILayoutManager::Resolve(
    UI& ui)
{
    const size_t maxPasses =
        std::max<size_t>(
            ui.GetElements().size(),
            1
        );

    for (size_t pass = 0; pass < maxPasses; ++pass)
    {
        bool moved = false;

        for (auto& sourcePtr : ui.GetElements())
        {
            if (!sourcePtr)
                continue;

            UIElement& source =
                *sourcePtr;

            //
            // NEW ANCHOR LAYOUT
            //

            if (!source.getLayout().Anchor.empty())
            {
                const sf::Vector2f before =
                    source.getPosition();

                ResolveParentAnchor(
                    ui,
                    source
                );

                if (source.getPosition() != before)
                    moved = true;

                continue;
            }

            //
            // OLD ATTACH LAYOUT
            //

            // The target was turned into an ID once, when the UI was
            // loaded (a bad reference was already reported there).
            if (source.getAttachToID() < 0)
                continue;

            UIElement* target =
                ui.GetElementByID(
                    source.getAttachToID()
                );

            if (!target)
                continue;

            const sf::Vector2f before =
                source.getPosition();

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

            if (source.getPosition() != before)
                moved = true;
        }

        if (!moved)
            break;
    }
}

void UILayoutManager::ResolveParentAnchor(
    UI& ui,
    UIElement& source
)
{
    if (source.getParentID() < 0)
        return;

    UIElement* parent =
        ui.GetElementByID(
            source.getParentID()
        );

    if (!parent)
        return;

    const Layout& layout =
        source.getLayout();

    sf::Vector2f position =
        source.getPosition();

    sf::Vector2f size =
        source.getSize();

    if (layout.Left > 0.0f)
        position.x = layout.Left;

    if (layout.Top > 0.0f)
        position.y = layout.Top;

    if (layout.Right > 0.0f)
    {
        size.x =
            parent->getSize().x -
            layout.Left -
            layout.Right;
    }

    if (layout.Bottom > 0.0f)
    {
        size.y =
            parent->getSize().y -
            layout.Top -
            layout.Bottom;
    }

    if (layout.Width > 0.0f)
        size.x = layout.Width;

    if (layout.Height > 0.0f)
        size.y = layout.Height;

    source.setPosition(position);
    source.setSize(size);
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