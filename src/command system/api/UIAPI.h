#pragma once

#include "APIWrapper.h"
#include "../CommandRegistry.h"
#include "../../application/ApplicationContext.h"

// Commands for the UI: ui.list, ui.open, ui.close, ui.toggle.
class UIAPI : public APIWrapper
{
public:

    explicit UIAPI(ApplicationContext& context);

    const char* Name() const override;

    void Register(CommandRegistry& registry) override;

private:

    CommandResult List();

    // mode: 1 = open, 0 = close, -1 = toggle
    CommandResult SetOpen(
        const CommandArgs& args,
        int mode,
        const char* usage
    );

private:

    ApplicationContext& m_Context;
};
