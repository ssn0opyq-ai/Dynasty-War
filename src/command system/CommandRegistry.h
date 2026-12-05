#pragma once

#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

using CommandArgs = std::vector<std::string>;

struct CommandResult
{
    bool Ok = true;

    // Text for the log (and for texts bound to a command).
    std::string Message;

    static CommandResult Success(std::string message = {})
    {
        return CommandResult{ true, std::move(message) };
    }

    static CommandResult Fail(std::string message)
    {
        return CommandResult{ false, std::move(message) };
    }
};

struct Command
{
    std::string Name;

    std::string Description;

    std::string Usage;

    std::function<CommandResult(const CommandArgs&)> Handler;

    // A query only reads data and changes nothing, so it is safe to run
    // it every frame (UIText "bind"). Everything else is a plain command.
    bool ReadOnly = false;
};

class CommandRegistry
{
public:

    using CommandHandler =
        std::function<CommandResult(const CommandArgs&)>;

    // Names are case-insensitive. Returns false if the name is empty,
    // contains spaces, has no handler or is already registered.
    bool RegisterCommand(
        const std::string& name,
        const std::string& description,
        const std::string& usage,
        CommandHandler handler
    );

    // The same, but for a read-only command (see Command::ReadOnly).
    bool RegisterQuery(
        const std::string& name,
        const std::string& description,
        const std::string& usage,
        CommandHandler handler
    );

    bool HasCommand(const std::string& name) const;

    const Command* GetCommand(const std::string& name) const;

    // Sorted by name.
    std::vector<const Command*> GetAllCommands() const;

private:

    bool AddCommand(
        const std::string& name,
        const std::string& description,
        const std::string& usage,
        CommandHandler handler,
        bool readOnly
    );

    static std::string Normalize(const std::string& name);

    std::map<std::string, Command> m_Commands;
};
