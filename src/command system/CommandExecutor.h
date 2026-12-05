#pragma once

#include <functional>
#include <string>
#include <vector>

#include "CommandRegistry.h"
#include "CommandQueue.h"

class CommandExecutor
{
public:

    using ResultCallback =
        std::function<void(
            const std::string& line,
            const CommandResult& result
        )>;

    CommandExecutor(
        CommandRegistry& registry,
        CommandQueue& queue
    );

    // Runs one command line right now.
    //
    // A line is "name arg1 arg2". Double quotes keep spaces inside one
    // argument. A line that starts with '/' is a shortcut for
    // "state.toggle <path>" (old button actions are State paths).
    CommandResult Execute(const std::string& line);

    // Runs a line only if it is a read-only command (a query), otherwise
    // refuses it. For things that run every frame, like a bound text.
    // Does not log. A line that starts with '/' is a shortcut for
    // "state.value <path>".
    CommandResult Query(const std::string& line);

    // Runs everything queued so far. Lines queued by the commands
    // themselves wait for the next call.
    void ProcessQueue();

    // The console can subscribe here to print results.
    void SetResultCallback(ResultCallback callback);

    // Splits a line into arguments: spaces separate, "quotes" group,
    // \" and \\ are escapes inside quotes.
    static std::vector<std::string> Tokenize(
        const std::string& line
    );

private:

    CommandResult Run(
        const std::vector<std::string>& tokens,
        bool queryOnly
    );

    CommandRegistry& m_Registry;

    CommandQueue& m_Queue;

    ResultCallback m_ResultCallback;
};
