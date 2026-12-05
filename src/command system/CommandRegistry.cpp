#include "CommandRegistry.h"

#include <algorithm>
#include <cctype>

#include <spdlog/spdlog.h>


std::string CommandRegistry::Normalize(
    const std::string& name)
{
    std::string result = name;

    std::transform(
        result.begin(),
        result.end(),
        result.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(std::tolower(c));
        }
    );

    return result;
}


bool CommandRegistry::RegisterCommand(
    const std::string& name,
    const std::string& description,
    const std::string& usage,
    CommandHandler handler)
{
    return AddCommand(
        name,
        description,
        usage,
        std::move(handler),
        false
    );
}


bool CommandRegistry::RegisterQuery(
    const std::string& name,
    const std::string& description,
    const std::string& usage,
    CommandHandler handler)
{
    return AddCommand(
        name,
        description,
        usage,
        std::move(handler),
        true
    );
}


bool CommandRegistry::AddCommand(
    const std::string& name,
    const std::string& description,
    const std::string& usage,
    CommandHandler handler,
    bool readOnly)
{
    const std::string key = Normalize(name);

    if (key.empty() ||
        std::any_of(key.begin(), key.end(),
            [](unsigned char c) { return std::isspace(c) != 0; }))
    {
        spdlog::error(
            "CommandRegistry: invalid command name '{}'",
            name
        );

        return false;
    }

    if (!handler)
    {
        spdlog::error(
            "CommandRegistry: command '{}' has no handler",
            name
        );

        return false;
    }

    if (m_Commands.contains(key))
    {
        spdlog::error(
            "CommandRegistry: command '{}' is already registered",
            name
        );

        return false;
    }

    m_Commands.emplace(
        key,
        Command{
            key,
            description,
            usage,
            std::move(handler),
            readOnly
        }
    );

    return true;
}


bool CommandRegistry::HasCommand(
    const std::string& name) const
{
    return m_Commands.contains(Normalize(name));
}


const Command* CommandRegistry::GetCommand(
    const std::string& name) const
{
    const auto it = m_Commands.find(Normalize(name));

    if (it == m_Commands.end())
        return nullptr;

    return &it->second;
}


std::vector<const Command*> CommandRegistry::GetAllCommands() const
{
    std::vector<const Command*> result;

    result.reserve(m_Commands.size());

    for (const auto& [name, command] : m_Commands)
        result.push_back(&command);

    return result;
}
