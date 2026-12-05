#include "Application.h"

#include <algorithm>

#include <imgui.h>
#include <imgui-SFML.h>

#include <spdlog/spdlog.h>

#include "../core/input/BindEvaluator.h"

#include "../command system/api/CoreAPI.h"
#include "../command system/api/DataAPI.h"
#include "../command system/api/UIAPI.h"


Application::Application()
    : m_Window(
        sf::VideoMode(1280, 720),
        "Dynasty War"
    )
    , m_Executor(m_Registry, m_Queue)
    , m_UILogic(m_DataManager, m_Queue, m_Executor)
    , m_Renderer(m_UILogic)
    , m_Context{
        m_Window,
        m_DataManager,
        m_UI,
        m_UILogic,
        m_Queue,
        *m_ConsoleBuffer
    }
{
    m_Window.setFramerateLimit(60);

    // From now on every log line also goes to the console output.
    m_ConsoleSink = std::make_shared<ConsoleSink>(m_ConsoleBuffer);

    m_ConsoleSink->set_pattern("[%H:%M:%S] [%l] %v");

    spdlog::default_logger()->sinks().push_back(m_ConsoleSink);
}


Application::~Application()
{
    auto& sinks = spdlog::default_logger()->sinks();

    sinks.erase(
        std::remove(sinks.begin(), sinks.end(), m_ConsoleSink),
        sinks.end()
    );

    if (m_ImGuiReady)
        ImGui::SFML::Shutdown();
}


bool Application::Initialize()
{
    if (!ImGui::SFML::Init(m_Window))
    {
        spdlog::critical(
            "ImGui-SFML init failed"
        );

        return false;
    }

    m_ImGuiReady = true;

    if (!m_DataManager.Initialize())
    {
        spdlog::critical(
            "Failed to initialize data"
        );

        return false;
    }

    if (!m_UI.Load(m_DataManager))
    {
        spdlog::critical(
            "Failed to create UI"
        );

        return false;
    }

    // Not fatal: broken binds are only reported.
    m_UILogic.ValidateBinds(m_UI);

    RegisterAPIs();

    return true;
}


void Application::RegisterAPIs()
{
    m_APIs.push_back(std::make_unique<CoreAPI>(m_Context));
    m_APIs.push_back(std::make_unique<DataAPI>(m_Context));
    m_APIs.push_back(std::make_unique<UIAPI>(m_Context));

    for (auto& api : m_APIs)
    {
        api->Register(m_Registry);

        spdlog::info(
            "API registered: {}",
            api->Name()
        );
    }
}


int Application::Run()
{
    while (m_Window.isOpen())
    {
        ProcessEvents();

        ImGui::SFML::Update(
            m_Window,
            m_DeltaClock.restart()
        );

        // Once per frame, after all events of this frame are known.
        EvaluateBinds();

        m_Layout.Resolve(m_UI);

        // Button clicks only push commands to the queue.
        m_Renderer.DrawAll(m_UI);

        // The one place where commands are executed.
        m_Executor.ProcessQueue();

        if (m_Window.isOpen())
        {
            m_Window.clear(
                sf::Color(30, 30, 30)
            );

            ImGui::SFML::Render(m_Window);

            m_Window.display();
        }
        else
        {
            // A command closed the window during this frame.
            ImGui::EndFrame();
        }

        m_Input.EndFrame();
    }

    return 0;
}


void Application::ProcessEvents()
{
    sf::Event event;

    while (m_Window.pollEvent(event))
    {
        ImGui::SFML::ProcessEvent(event);

        m_Input.Update(event);
        //spdlog::warn("--------{}",static_cast<int>( event.key.code)); // test
        if (event.type == sf::Event::Closed)
            m_Window.close();
    }
}


void Application::EvaluateBinds()
{
    // Typing in a text field must not trigger hotkeys.
    if (ImGui::GetIO().WantTextInput)
        return;

    for (const auto& [category, list] :
        m_DataManager.GetBindManager().GetBinds())
    {
        for (const auto& bind : list)
        {
            if (!BindEvaluator::IsTriggered(bind, m_Input))
                continue;

            for (const auto& action : bind.Action)
                m_Queue.Push(action);
        }
    }
}
