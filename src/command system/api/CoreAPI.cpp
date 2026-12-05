#include "CoreAPI.h"

#include <algorithm>
#include <string>

#include <SFML/Graphics/RenderWindow.hpp>

#include "../../core/ConsoleBuffer.h"
#include "../../core/DataManager.h"
#include "../../core/StateManager.h"

#include "../../ui/UI.h"
#include "../../ui/UILogic.h"
#include "../../ui/elements/UIInput.h"


namespace
{
    // State that the Console window is bound to (ConsoleWindow.json).
    const char* const CONSOLE_STATE = "/states/app/console";

    // The input that console.submit reads when no argument is given.
    const char* const CONSOLE_INPUT = "consoleInput";

    bool IsNumber(const std::string& text)
    {
        return !text.empty() &&
            text.size() <= 6 &&
            std::all_of(
                text.begin(),
                text.end(),
                [](unsigned char c)
                {
                    return std::isdigit(c) != 0;
                }
            );
    }
}


CoreAPI::CoreAPI(ApplicationContext& context)
    : m_Context(context)
{
}


const char* CoreAPI::Name() const
{
    return "core";
}


void CoreAPI::Register(CommandRegistry& registry)
{
    registry.RegisterQuery(
        "help",
        "Show all commands or details of one command",
        "help [command]",
        [this, &registry](const CommandArgs& args)
        {
            return Help(registry, args);
        }
    );

    registry.RegisterQuery(
        "list",
        "Show the names of all commands",
        "list",
        [this, &registry](const CommandArgs&)
        {
            return List(registry);
        }
    );

    registry.RegisterQuery(
        "echo",
        "Print the arguments",
        "echo <text...>",
        [this](const CommandArgs& args)
        {
            return Echo(args);
        }
    );

    registry.RegisterCommand(
        "console",
        "Open or close the console window",
        "console",
        [this](const CommandArgs&)
        {
            return Console();
        }
    );

    registry.RegisterCommand(
        "console.submit",
        "Run the text of a console input as a command",
        "console.submit [input id or name]",
        [this](const CommandArgs& args)
        {
            return SubmitConsole(args);
        }
    );

    registry.RegisterCommand(
        "console.clear",
        "Clear the console output",
        "console.clear",
        [this](const CommandArgs&)
        {
            return ConsoleClear();
        }
    );

    registry.RegisterQuery(
        "console.get.out",
        "Show the console output (all lines or the last N)",
        "console.get.out [count]",
        [this](const CommandArgs& args)
        {
            return ConsoleGetOut(args);
        }
    );

    registry.RegisterCommand(
        "close",
        "Close the game",
        "close",
        [this](const CommandArgs&)
        {
            return Close();
        }
    );
}


CommandResult CoreAPI::Help(
    const CommandRegistry& registry,
    const CommandArgs& args) const
{
    if (!args.empty())
    {
        const Command* command = registry.GetCommand(args[0]);

        if (!command)
        {
            return CommandResult::Fail(
                "Unknown command: " + args[0]
            );
        }

        return CommandResult::Success(
            "Usage: " + command->Usage +
            "\n" + command->Description
        );
    }

    const auto commands = registry.GetAllCommands();

    size_t width = 0;

    for (const Command* command : commands)
        width = std::max(width, command->Name.size());

    std::string text = "Commands:";

    for (const Command* command : commands)
    {
        text += "\n  " + command->Name;

        text.append(
            width - command->Name.size() + 2,
            ' '
        );

        text += "- " + command->Description;
    }

    text += "\nType 'help <command>' for details.";

    return CommandResult::Success(text);
}


CommandResult CoreAPI::List(
    const CommandRegistry& registry) const
{
    std::string text;

    for (const Command* command : registry.GetAllCommands())
    {
        if (!text.empty())
            text += ' ';

        text += command->Name;
    }

    return CommandResult::Success(text);
}


CommandResult CoreAPI::Echo(
    const CommandArgs& args) const
{
    std::string text;

    for (const std::string& arg : args)
    {
        if (!text.empty())
            text += ' ';

        text += arg;
    }

    return CommandResult::Success(text);
}


CommandResult CoreAPI::Console()
{
    auto& states = m_Context.dataManager.GetStateManager();

    if (!states.HaveState(CONSOLE_STATE))
    {
        return CommandResult::Fail(
            std::string("State not found: ") + CONSOLE_STATE
        );
    }

    states.SwitchState(CONSOLE_STATE);

    const bool opened =
        states.GetState(CONSOLE_STATE).get<bool>();

    return CommandResult::Success(
        opened ? "Console opened" : "Console closed"
    );
}


CommandResult CoreAPI::SubmitConsole(
    const CommandArgs& args)
{
    if (args.size() > 1)
    {
        return CommandResult::Fail(
            "Usage: console.submit [input id or name]"
        );
    }

    const std::string ref =
        args.empty() ? CONSOLE_INPUT : args[0];

    std::string error;

    UIElement* element =
        m_Context.ui.FindByRef(ref, &error);

    if (!element)
        return CommandResult::Fail(error);

    UIInput* input =
        dynamic_cast<UIInput*>(element);

    if (!input)
    {
        return CommandResult::Fail(
            "'" + ref + "' is not an input"
        );
    }

    // The typed line goes to the command queue and runs next frame.
    // An empty input is simply ignored.
    m_Context.uiLogic.SubmitInput(*input);

    return CommandResult::Success();
}


CommandResult CoreAPI::ConsoleClear()
{
    m_Context.consoleBuffer.Clear();

    return CommandResult::Success();
}


CommandResult CoreAPI::ConsoleGetOut(
    const CommandArgs& args) const
{
    size_t count = 0;

    if (args.size() > 1)
    {
        return CommandResult::Fail(
            "Usage: console.get.out [count]"
        );
    }

    if (args.size() == 1)
    {
        if (!IsNumber(args[0]))
        {
            return CommandResult::Fail(
                "count must be a positive number"
            );
        }

        count = std::stoul(args[0]);
    }

    return CommandResult::Success(
        m_Context.consoleBuffer.Join(count)
    );
}


CommandResult CoreAPI::Close()
{
    m_Context.window.close();

    return CommandResult::Success("Closing");
}
