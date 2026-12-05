#pragma once

#include "APIWrapper.h"
#include "../CommandRegistry.h"
#include "../../application/ApplicationContext.h"

// Application level commands:
// help, list, echo, console, console.submit, console.clear,
// console.get.out, close.
class CoreAPI : public APIWrapper
{
public:

    explicit CoreAPI(ApplicationContext& context);

    const char* Name() const override;

    void Register(CommandRegistry& registry) override;

private:

    CommandResult Help(
        const CommandRegistry& registry,
        const CommandArgs& args
    ) const;

    CommandResult List(
        const CommandRegistry& registry
    ) const;

    CommandResult Echo(
        const CommandArgs& args
    ) const;

    CommandResult Console();

    // Runs the text of a console input as a command.
    CommandResult SubmitConsole(
        const CommandArgs& args
    );

    CommandResult ConsoleClear();

    CommandResult ConsoleGetOut(
        const CommandArgs& args
    ) const;

    CommandResult Close();

private:

    ApplicationContext& m_Context;
};
