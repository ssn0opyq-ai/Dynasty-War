#include "InputManager.h"


void InputManager::Update(
    const sf::Event& event)
{
    // A key held down while the window loses focus never sends
    // KeyReleased, so reset everything.
    if (event.type == sf::Event::LostFocus)
    {
        m_Keys.clear();
        return;
    }

    if (event.type != sf::Event::KeyPressed &&
        event.type != sf::Event::KeyReleased)
        return;

    const int key = event.key.code;

    // sf::Keyboard::Unknown is -1.
    if (key < 0)
        return;

    KeyState& state = m_Keys[key];

    if (event.type == sf::Event::KeyPressed)
    {
        // OS key repeat sends KeyPressed again while the key is held.
        if (!state.Down)
            state.Clicked = true;

        state.Down = true;
    }
    else
    {
        state.Down = false;
        state.Released = true;
    }
}


void InputManager::EndFrame()
{
    for (auto& [key, state] : m_Keys)
    {
        state.Clicked = false;
        state.Released = false;
    }
}


const KeyState* InputManager::Find(
    int key) const
{
    const auto it = m_Keys.find(key);

    if (it == m_Keys.end())
        return nullptr;

    return &it->second;
}


bool InputManager::Pressed(
    int key) const
{
    const KeyState* state = Find(key);
    return state && state->Down;
}


bool InputManager::Clicked(
    int key) const
{
    const KeyState* state = Find(key);
    return state && state->Clicked;
}


bool InputManager::Released(
    int key) const
{
    const KeyState* state = Find(key);
    return state && state->Released;
}
