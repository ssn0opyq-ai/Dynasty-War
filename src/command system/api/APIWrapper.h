#pragma once

class CommandRegistry;

// A group of commands (core, data, ui, ...).
//
// An API does not execute anything by itself: at startup it registers
// its commands in the registry, and the executor calls them later.
// API objects must live as long as the registry.
class APIWrapper
{
public:

    virtual ~APIWrapper();

    virtual const char* Name() const = 0;

    virtual void Register(CommandRegistry& registry) = 0;
};
