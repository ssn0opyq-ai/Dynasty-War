#include "UIElement.h"

const sf::Vector2f& UIElement::getSize() const
{
    return Size;
}

const sf::Vector2f& UIElement::getPosition() const
{
    return Position;
}

const std::string& UIElement::getName() const
{
    return Name;
}

bool UIElement::isOpen() const
{
    return Open;
}

bool UIElement::getIsActive() const
{
    return IsActive;
}

bool UIElement::getIsVisible() const
{
    return IsVisible;
}

const sf::Color& UIElement::getColor() const
{
    return Color;
}

const std::string& UIElement::getAttachTo() const
{
    return AttachTo;
}

const std::string& UIElement::getSide() const
{
    return Side;
}

float UIElement::getPaddingLeft() const
{
    return PaddingLeft;
}

float UIElement::getPaddingRight() const
{
    return PaddingRight;
}

float UIElement::getPaddingTop() const
{
    return PaddingTop;
}

float UIElement::getPaddingBottom() const
{
    return PaddingBottom;
}

const std::vector<std::string>&
UIElement::getFlags() const
{
    return Flags;
}

const int& UIElement::getID() const
{
    return id;
}

const int& UIElement::getParentID() const
{
    return parentID;
}

const int& UIElement::getAttachToID() const
{
    return AttachToID;
}

const std::string& UIElement::getOpenBind() const
{
    return OpenBind;
}

const Layout& UIElement::getLayout() const
{
    return m_layout;
}

void UIElement::setName(
    const std::string& name)
{
    Name = name;
}

void UIElement::setPosition(
    const sf::Vector2f& position)
{
    Position = position;
}

void UIElement::setSize(
    const sf::Vector2f& size)
{
    Size = size;
}

void UIElement::setOpen(
    bool isOpen)
{
    Open = isOpen;
}

void UIElement::setColor(
    const sf::Color& color)
{
    Color = color;
}

void UIElement::setAttachTo(
    const std::string& attachTo)
{
    AttachTo = attachTo;
}

void UIElement::setSide(
    const std::string& side)
{
    Side = side;
}

void UIElement::setPaddingLeft(
    float padding)
{
    PaddingLeft = padding;
}

void UIElement::setPaddingRight(
    float padding)
{
    PaddingRight = padding;
}

void UIElement::setPaddingTop(
    float padding)
{
    PaddingTop = padding;
}

void UIElement::setPaddingBottom(
    float padding)
{
    PaddingBottom = padding;
}

void UIElement::setIsActive(
    bool active)
{
    IsActive = active;
}

void UIElement::setIsVisible(
    bool visible)
{
    IsVisible = visible;
}

void UIElement::setFlags(
    const std::vector<std::string>& flags)
{
    Flags = flags;
}

void UIElement::setID(int ID)
{
    id = ID;
}

void UIElement::setParentID(const int& ID)
{
    parentID = ID;
}

void UIElement::setAttachToID(int ID)
{
    AttachToID = ID;
}

void UIElement::setOpenBind(const std::string& bind)
{
    OpenBind = bind;
}

void UIElement::setLayout(const Layout& layout)
{
    m_layout = layout;
}
