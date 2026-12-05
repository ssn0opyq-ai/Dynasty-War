#include "DataAPI.h"

#include <string>

#include <nlohmann/json.hpp>

#include "../../core/DataManager.h"
#include "../../core/StateManager.h"


namespace
{
    // An empty path would address the whole State tree.
    bool IsPath(const std::string& path)
    {
        return !path.empty() && path.front() == '/';
    }

    // "true", "5", "[1,2]" are JSON, anything else is plain text.
    nlohmann::json ParseValue(const std::string& text)
    {
        nlohmann::json value =
            nlohmann::json::parse(text, nullptr, false);

        if (value.is_discarded())
            return text;

        return value;
    }

    bool SameKind(
        const nlohmann::json& a,
        const nlohmann::json& b)
    {
        if (a.is_number() && b.is_number())
            return true;

        return a.type() == b.type();
    }
}


DataAPI::DataAPI(ApplicationContext& context)
    : m_Context(context)
{
}


const char* DataAPI::Name() const
{
    return "data";
}


void DataAPI::Register(CommandRegistry& registry)
{
    registry.RegisterQuery(
        "state.get",
        "Show the value of a State",
        "state.get <path>",
        [this](const CommandArgs& args)
        {
            return StateGet(args);
        }
    );

    registry.RegisterQuery(
        "state.value",
        "Show only the value of a State (for texts bound to States)",
        "state.value <path>",
        [this](const CommandArgs& args)
        {
            return StateValue(args);
        }
    );

    registry.RegisterCommand(
        "state.set",
        "Set a State (the type of the value must not change)",
        "state.set <path> <value>",
        [this](const CommandArgs& args)
        {
            return StateSet(args);
        }
    );

    registry.RegisterCommand(
        "state.toggle",
        "Switch a boolean State",
        "state.toggle <path>",
        [this](const CommandArgs& args)
        {
            return StateToggle(args);
        }
    );
}


CommandResult DataAPI::StateGet(
    const CommandArgs& args)
{
    if (args.size() != 1)
        return CommandResult::Fail("Usage: state.get <path>");

    const std::string& path = args[0];

    if (!IsPath(path))
        return CommandResult::Fail("Path must start with '/'");

    auto& states = m_Context.dataManager.GetStateManager();

    if (!states.HaveState(path))
        return CommandResult::Fail("State not found: " + path);

    return CommandResult::Success(
        path + " = " + states.GetState(path).dump()
    );
}


CommandResult DataAPI::StateValue(
    const CommandArgs& args)
{
    if (args.size() != 1)
        return CommandResult::Fail("Usage: state.value <path>");

    const std::string& path = args[0];

    if (!IsPath(path))
        return CommandResult::Fail("Path must start with '/'");

    auto& states = m_Context.dataManager.GetStateManager();

    if (!states.HaveState(path))
        return CommandResult::Fail("State not found: " + path);

    const nlohmann::json& value = states.GetState(path);

    // A string without quotes, everything else as JSON.
    return CommandResult::Success(
        value.is_string() ? value.get<std::string>() : value.dump()
    );
}


CommandResult DataAPI::StateSet(
    const CommandArgs& args)
{
    if (args.size() != 2)
        return CommandResult::Fail("Usage: state.set <path> <value>");

    const std::string& path = args[0];

    if (!IsPath(path))
        return CommandResult::Fail("Path must start with '/'");

    auto& states = m_Context.dataManager.GetStateManager();

    if (!states.HaveState(path))
        return CommandResult::Fail("State not found: " + path);

    const nlohmann::json before = states.GetState(path);

    const nlohmann::json value = ParseValue(args[1]);

    if (!SameKind(before, value))
    {
        return CommandResult::Fail(
            "Type mismatch: " + path + " is " +
            before.type_name() + ", got " + value.type_name()
        );
    }

    if (!states.SetState(path, value))
        return CommandResult::Fail("Failed to set: " + path);

    return CommandResult::Success(
        path + ": " + before.dump() + " -> " + value.dump()
    );
}


CommandResult DataAPI::StateToggle(
    const CommandArgs& args)
{
    if (args.size() != 1)
        return CommandResult::Fail("Usage: state.toggle <path>");

    const std::string& path = args[0];

    if (!IsPath(path))
        return CommandResult::Fail("Path must start with '/'");

    auto& states = m_Context.dataManager.GetStateManager();

    if (!states.HaveState(path))
        return CommandResult::Fail("State not found: " + path);

    if (!states.GetState(path).is_boolean())
        return CommandResult::Fail("State is not boolean: " + path);

    const bool before = states.GetState(path).get<bool>();

    states.SwitchState(path);

    const bool after = states.GetState(path).get<bool>();

    return CommandResult::Success(
        path + ": " +
        (before ? "true" : "false") + " -> " +
        (after ? "true" : "false")
    );
}
