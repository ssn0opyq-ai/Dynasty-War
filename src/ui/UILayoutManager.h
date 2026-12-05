#pragma once

#include "UI.h"

class UILayoutManager
{
public:

    void Resolve(
        UI& ui
    );

private:

    void ResolveParentAnchor(
        UI& ui,
        UIElement& source
    );

    void AttachRight(
        UIElement& source,
        const UIElement& target
    );

    void AttachLeft(
        UIElement& source,
        const UIElement& target
    );

    void AttachTop(
        UIElement& source,
        const UIElement& target
    );

    void AttachBottom(
        UIElement& source,
        const UIElement& target
    );
};