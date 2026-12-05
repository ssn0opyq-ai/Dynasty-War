#pragma once

namespace sf
{
    class RenderWindow;
}

class DataManager;
class UI;
class UILogic;
class CommandQueue;
class ConsoleBuffer;

// Everything an API module may need. References only, no logic.
struct ApplicationContext
{
    sf::RenderWindow& window;
    DataManager& dataManager;
    UI& ui;
    UILogic& uiLogic;
    CommandQueue& commandQueue;
    ConsoleBuffer& consoleBuffer;
};
