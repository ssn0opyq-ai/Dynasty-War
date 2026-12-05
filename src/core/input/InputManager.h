#pragma once

#include <unordered_map>
#include <SFML/Window/Event.hpp>

struct KeyState
{
    bool Down = false;       // held right now
    bool Clicked = false;    // went down during this frame
    bool Released = false;   // went up during this frame
};

class InputManager
{
public:

    // Call for every event from window.pollEvent().
    void Update(
        const sf::Event& event
    );

    // Call once at the end of every frame.
    void EndFrame();

    // Key is held.
    bool Pressed(
        int key
    ) const;

    // Key went down in this frame (once per physical press).
    bool Clicked(
        int key
    ) const;

    // Key went up in this frame.
    bool Released(
        int key
    ) const;

private:

    const KeyState* Find(
        int key
    ) const;

    std::unordered_map<
        int,
        KeyState
    > m_Keys;
};
