#pragma once

#include "APIWrapper.h"
#include "../CommandRegistry.h"
#include "../../application/ApplicationContext.h"

// Commands for States: state.get, state.value, state.set, state.toggle.
class DataAPI : public APIWrapper
{
public:

    explicit DataAPI(ApplicationContext& context);

    const char* Name() const override;

    void Register(CommandRegistry& registry) override;

private:

    CommandResult StateGet(const CommandArgs& args);

    CommandResult StateValue(const CommandArgs& args);

    CommandResult StateSet(const CommandArgs& args);

    CommandResult StateToggle(const CommandArgs& args);

private:

    ApplicationContext& m_Context;
};
