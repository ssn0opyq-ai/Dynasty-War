#include "CommandExecutor.h"

#include <cctype>
#include <exception>

#include <spdlog/spdlog.h>


CommandExecutor::CommandExecutor(
    CommandRegistry& registry,
    CommandQueue& queue)
    : m_Registry(registry)
    , m_Queue(queue)
{
}


void CommandExecutor::SetResultCallback(
    ResultCallback callback)
{
    m_ResultCallback = std::move(callback);
}


std::vector<std::string> CommandExecutor::Tokenize(
    const std::string& line)
{
    std::vector<std::string> tokens;

    std::string current;

    bool inQuotes = false;

    // True once the current token has started (even if it is "").
    bool started = false;

    for (size_t i = 0; i < line.size(); ++i)
    {
        const char c = line[i];

        if (inQuotes)
        {
            if (c == '\\' &&
                i + 1 < line.size() &&
                (line[i + 1] == '"' || line[i + 1] == '\\'))
            {
                current += line[++i];
            }
            else if (c == '"')
            {
                inQuotes = false;
            }
            else
            {
                current += c;
            }
        }
        else if (c == '"')
        {
            inQuotes = true;
            started = true;
        }
        else if (std::isspace(static_cast<unsigned char>(c)))
        {
            if (started)
            {
                tokens.push_back(current);
                current.clear();
                started = false;
            }
        }
        else
        {
            current += c;
            started = true;
        }
    }

    // An unclosed quote simply ends with the line.
    if (started)
        tokens.push_back(current);

    return tokens;
}


CommandResult CommandExecutor::Run(
    const std::vector<std::string>& tokens,
    bool queryOnly)
{
    const Command* command = m_Registry.GetCommand(tokens[0]);

    if (!command)
    {
        return CommandResult::Fail(
            "Unknown command: " + tokens[0] + " (try 'help')"
        );
    }

    if (queryOnly && !command->ReadOnly)
    {
        return CommandResult::Fail(
            "'" + command->Name + "' is not a query"
        );
    }

    const CommandArgs args(tokens.begin() + 1, tokens.end());

    try
    {
        return command->Handler(args);
    }
    catch (const std::exception& e)
    {
        return CommandResult::Fail(
            command->Name + ": " + e.what()
        );
    }
}


CommandResult CommandExecutor::Execute(
    const std::string& line)
{
    std::vector<std::string> tokens = Tokenize(line);

    if (tokens.empty())
        return CommandResult::Success();

    // "/states/app/console" -> "state.toggle /states/app/console"
    if (!tokens[0].empty() && tokens[0].front() == '/')
        tokens.insert(tokens.begin(), "state.toggle");

    return Run(tokens, false);
}


CommandResult CommandExecutor::Query(
    const std::string& line)
{
    std::vector<std::string> tokens = Tokenize(line);

    if (tokens.empty())
        return CommandResult::Success();

    // "/states/app/console" -> "state.value /states/app/console"
    if (!tokens[0].empty() && tokens[0].front() == '/')
        tokens.insert(tokens.begin(), "state.value");

    return Run(tokens, true);
}


void CommandExecutor::ProcessQueue()
{
    for (const std::string& line : m_Queue.TakeAll())
    {
        const CommandResult result = Execute(line);

        spdlog::info("Command: {}", line);

        if (!result.Message.empty())
        {
            if (result.Ok)
                spdlog::info("  {}", result.Message);
            else
                spdlog::warn("  {}", result.Message);
        }
        else if (!result.Ok)
        {
            spdlog::warn("  Command failed: {}", line);
        }

        if (m_ResultCallback)
            m_ResultCallback(line, result);
    }
}
