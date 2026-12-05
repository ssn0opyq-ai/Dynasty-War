#pragma once

#include <memory>
#include <vector>

#include <SFML/Graphics.hpp>

#include "ApplicationContext.h"

#include "../core/ConsoleBuffer.h"
#include "../core/ConsoleSink.h"
#include "../core/DataManager.h"
#include "../core/input/InputManager.h"

#include "../ui/UI.h"
#include "../ui/UILogic.h"
#include "../ui/UIRenderer.h"
#include "../ui/UILayoutManager.h"

#include "../command system/CommandRegistry.h"
#include "../command system/CommandQueue.h"
#include "../command system/CommandExecutor.h"
#include "../command system/api/APIWrapper.h"

// Owns every subsystem and runs the frame loop.
//
// Frame stages, in order:
//   events -> binds -> UI layout and drawing -> command execution -> render
//
// Binds, buttons (and later the console) only push command lines to the
// queue. Commands are executed in one place, once per frame.
class Application
{
public:

    Application();

    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    // Loads configs, builds the UI, registers the APIs.
    bool Initialize();

    int Run();

private:

    void ProcessEvents();

    void EvaluateBinds();

    void RegisterAPIs();

private:

    // Members are created in this order and destroyed in reverse.

    // Output of the console. Filled by spdlog through the sink.
    std::shared_ptr<ConsoleBuffer> m_ConsoleBuffer =
        std::make_shared<ConsoleBuffer>();

    std::shared_ptr<ConsoleSink> m_ConsoleSink;

    sf::RenderWindow m_Window;

    DataManager m_DataManager;

    UI m_UI;

    InputManager m_Input;

    CommandRegistry m_Registry;

    CommandQueue m_Queue;

    CommandExecutor m_Executor;

    UILogic m_UILogic;

    UIRenderer m_Renderer;

    UILayoutManager m_Layout;

    ApplicationContext m_Context;

    std::vector<std::unique_ptr<APIWrapper>> m_APIs;

    sf::Clock m_DeltaClock;

    bool m_ImGuiReady = false;
};
