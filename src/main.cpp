#include <SFML/Graphics.hpp>

#include <imgui.h>
#include <imgui-SFML.h>

#include <spdlog/spdlog.h>

#include "core/DataManager.h"

#include "ui/UI.h"
#include "ui/UIRenderer.h"
#include "ui/UILayoutManager.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode(1280, 720),
        "Dynasty War"
    );

    window.setFramerateLimit(
        60
    );

    if (!ImGui::SFML::Init(window))
    {
        spdlog::critical(
            "ImGui-SFML init failed"
        );

        return -1;
    }

    DataManager dataManager;

    if (!dataManager.loadUIConfigs())
    {
        spdlog::critical(
            "Failed to load UI configs"
        );

        return -1;
    }

    if (!dataManager.loadStates())
    {
        spdlog::critical(
            "Failed to load states configs"
        );

        return -2;
    }
    
    UI ui;

    if (!ui.Load(dataManager))
    {
        spdlog::critical(
            "Failed to create UI"
        );

        return -1;
    }

    UIRenderer renderer(dataManager);

    UILayoutManager layoutManager;

    sf::Clock deltaClock;

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(
                event
            );

            if (event.type ==
                sf::Event::Closed)
            {
                window.close();
            }
        }

        ImGui::SFML::Update(
            window,
            deltaClock.restart()
        );

        layoutManager.Resolve(
            ui
        );

        renderer.DrawAll(
            ui
        );

        window.clear(
            sf::Color(
                30,
                30,
                30
            )
        );

        ImGui::SFML::Render(
            window
        );

        window.display();
    }

    ImGui::SFML::Shutdown();

    return 0;
}