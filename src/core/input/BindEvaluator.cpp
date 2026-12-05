#include "BindEvaluator.h"

#include <algorithm>
#include <cctype>


bool BindEvaluator::IsTriggered(
    const Bind& bind,
    const InputManager& input)
{
    if (bind.Keys.empty())
        return false;

    // NO_KEY (-1) and INVALID_KEY (-2): the bind is not usable.
    for (const int key : bind.Keys)
    {
        if (key < 0)
            return false;
    }

    const auto all = [&](auto predicate)
    {
        return std::all_of(
            bind.Keys.begin(),
            bind.Keys.end(),
            predicate
        );
    };

    const auto any = [&](auto predicate)
    {
        return std::any_of(
            bind.Keys.begin(),
            bind.Keys.end(),
            predicate
        );
    };

    // hold: every key is held right now.
    if ((bind.TriggerMask & TriggerHold) &&
        all([&](int k) { return input.Pressed(k); }))
        return true;

    // press: every key is down (or went down in this frame, so even
    // a tap shorter than a frame counts) and one of them is new.
    if ((bind.TriggerMask & TriggerPress) &&
        all([&](int k) { return input.Pressed(k) || input.Clicked(k); }) &&
        any([&](int k) { return input.Clicked(k); }))
        return true;

    // release: every key was down before the release and one of them
    // went up in this frame. The next release of the same chord does
    // not fire again, because the other keys are already up.
    if ((bind.TriggerMask & TriggerRelease) &&
        all([&](int k) { return input.Pressed(k) || input.Released(k); }) &&
        any([&](int k) { return input.Released(k); }))
        return true;

    return false;
}


unsigned BindEvaluator::ParseTrigger(
    const std::string& text,
    std::string* unknown)
{
    unsigned mask = TriggerNone;

    std::string token;

    const auto flush = [&]()
    {
        if (token.empty())
            return;

        if (token == "press")
            mask |= TriggerPress;

        else if (token == "hold")
            mask |= TriggerHold;

        else if (token == "release" || token == "click")
            mask |= TriggerRelease;

        else if (unknown)
        {
            if (!unknown->empty())
                *unknown += ", ";

            *unknown += token;
        }

        token.clear();
    };

    for (const char c : text)
    {
        if (c == '+')
            flush();

        else if (c == ' ' || c == '\t')
            continue;

        else
            token += static_cast<char>(
                std::tolower(static_cast<unsigned char>(c))
            );
    }

    flush();

    return mask;
}
