#pragma once

#include <string>

#include "BindManager.h"
#include "InputManager.h"

class BindEvaluator
{
public:

    // Triggers (can be combined with '+', order does not matter):
    //   press   - the key went down in this frame (once per press).
    //   hold    - the key is held (every frame).
    //   release - the key went up in this frame (press + hold + release
    //             is a full click).
    //   click   - alias of release.
    //
    // For a chord (several keys) all keys must be involved:
    //   press   - all keys are down, the last one went down just now;
    //   release - all keys were down, one of them went up just now.
    //
    // If several triggers match in one frame the result is still a
    // single 'true', so an action runs once per frame.
    static bool IsTriggered(
        const Bind& bind,
        const InputManager& input
    );

    // "click + press" -> TriggerRelease | TriggerPress.
    // Unknown words are collected into 'unknown' (comma separated).
    static unsigned ParseTrigger(
        const std::string& text,
        std::string* unknown = nullptr
    );
};
