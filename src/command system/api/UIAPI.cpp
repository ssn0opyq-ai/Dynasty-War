#include "UIAPI.h"

#include <algorithm>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "../../ui/UI.h"
#include "../../ui/UIElement.h"
#include "../../ui/UILogic.h"
#include "../../ui/elements/UIPopUp.h"


UIAPI::UIAPI(ApplicationContext& context)
    : m_Context(context)
{
}


const char* UIAPI::Name() const
{
    return "ui";
}


void UIAPI::Register(CommandRegistry& registry)
{
    registry.RegisterQuery(
        "ui.list",
        "List all UI elements",
        "ui.list",
        [this](const CommandArgs&)
        {
            return List();
        }
    );

    registry.RegisterCommand(
        "ui.open",
        "Open a window or a popup",
        "ui.open <id or name>",
        [this](const CommandArgs& args)
        {
            return SetOpen(args, 1, "ui.open <id or name>");
        }
    );

    registry.RegisterCommand(
        "ui.close",
        "Close a window or a popup",
        "ui.close <id or name>",
        [this](const CommandArgs& args)
        {
            return SetOpen(args, 0, "ui.close <id or name>");
        }
    );

    registry.RegisterCommand(
        "ui.toggle",
        "Open a window or a popup, or close it if it is open",
        "ui.toggle <id or name>",
        [this](const CommandArgs& args)
        {
            return SetOpen(args, -1, "ui.toggle <id or name>");
        }
    );
}


CommandResult UIAPI::List()
{
    std::vector<const UIElement*> elements;

    for (const auto& element : m_Context.ui.GetElements())
        elements.push_back(element.get());

    std::sort(
        elements.begin(),
        elements.end(),
        [](const UIElement* a, const UIElement* b)
        {
            return a->getID() < b->getID();
        }
    );

    std::ostringstream text;

    text << "UI elements: " << elements.size();

    for (const UIElement* element : elements)
    {
        const std::string_view type = element->GetType();

        std::string open = "-";

        if (type == "Window")
        {
            open = m_Context.uiLogic.IsOpenRequested(*element)
                ? "open" : "closed";
        }
        else if (type == "popUp")
        {
            open = m_Context.uiLogic.IsPopupRequested(
                static_cast<const UIPopUp&>(*element))
                ? "open" : "closed";
        }

        text << "\n  id " << element->getID()
            << " | " << element->getName()
            << " | " << type
            << " | parent " << element->getParentID()
            << " | " << open;
    }

    return CommandResult::Success(text.str());
}


CommandResult UIAPI::SetOpen(
    const CommandArgs& args,
    int mode,
    const char* usage)
{
    if (args.size() != 1)
        return CommandResult::Fail(std::string("Usage: ") + usage);

    std::string error;

    UIElement* element =
        m_Context.ui.FindByRef(args[0], &error);

    if (!element)
        return CommandResult::Fail(error);

    const std::string_view type = element->GetType();

    if (type != "Window" && type != "popUp")
    {
        return CommandResult::Fail(
            args[0] + " is a " + std::string(type) +
            ", only windows and popups can be opened"
        );
    }

    // A popup is opened only through its State.
    if (type == "popUp" && element->getOpenBind().empty())
        return CommandResult::Fail(args[0] + " has no open bind");

    const bool current = (type == "popUp")
        ? m_Context.uiLogic.IsPopupRequested(
            static_cast<const UIPopUp&>(*element))
        : m_Context.uiLogic.IsOpenRequested(*element);

    const bool target = (mode < 0) ? !current : (mode != 0);

    if (!m_Context.uiLogic.SetOpen(*element, target))
        return CommandResult::Fail("Failed to change: " + args[0]);

    return CommandResult::Success(
        element->getName() + " (id " +
        std::to_string(element->getID()) + ")" +
        (target ? ": opened" : ": closed")
    );
}
