#pragma once

#include <string>
#include <vector>

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>

struct Layout
{
    std::string Anchor;

    float Left = 0.0f;
    float Right = 0.0f;
    float Top = 0.0f;
    float Bottom = 0.0f;

    float Width = 0.0f;
    float Height = 0.0f;
};

class UIElement
{
public:

    UIElement() = default;

    virtual ~UIElement() = default;

    virtual const char* GetType() const = 0;

public:

    const sf::Vector2f& getSize() const;
    const sf::Vector2f& getPosition() const;

    const std::string& getName() const;

    bool isOpen() const;

    bool getIsActive() const;

    bool getIsVisible() const;

    const sf::Color& getColor() const;

    const std::string& getAttachTo() const;

    const std::string& getSide() const;

    float getPaddingLeft() const;
    float getPaddingRight() const;
    float getPaddingTop() const;
    float getPaddingBottom() const;

    const std::vector<std::string>& getFlags() const;

    const int& getID() const;
    const int& getParentID() const;

    // ID of the "attach" target, resolved once when the UI is loaded.
    // -1 = not attached.
    const int& getAttachToID() const;

    const std::string& getOpenBind() const;

    const Layout& getLayout() const;

public:
    void setName(
        const std::string& name
    );

    void setPosition(
        const sf::Vector2f& position
    );

    void setSize(
        const sf::Vector2f& size
    );

    void setOpen(
        bool isOpen
    );

    void setColor(
        const sf::Color& color
    );

    void setAttachTo(
        const std::string& attachTo
    );

    void setSide(
        const std::string& side
    );

    void setPaddingLeft(
        float padding
    );

    void setPaddingRight(
        float padding
    );

    void setPaddingTop(
        float padding
    );

    void setPaddingBottom(
        float padding
    );

    void setIsActive(
        bool active
    );

    void setIsVisible(
        bool visible
    );

    void setFlags(
        const std::vector<std::string>& flags
    );

    void setID(
        int ID
    );

    void setParentID(
        const int& ID
    );

    void setAttachToID(
        int ID
    );

    void setOpenBind(
        const std::string& bind
    );

    void setLayout(
        const Layout& layout
    );

protected:

    std::string Name;

    bool Open = true;

    bool IsActive = true;

    bool IsVisible = true;

    sf::Vector2f Position;

    sf::Vector2f Size;

    std::vector<std::string> Flags;

    sf::Color Color =
    {
        0,
        0,
        0,
        255
    };

    std::string AttachTo;

    std::string Side;

    float PaddingLeft = 0.0f;

    float PaddingRight = 0.0f;

    float PaddingTop = 0.0f;

    float PaddingBottom = 0.0f;

    int id = -1;

    int parentID = -1;

    int AttachToID = -1;

    std::string OpenBind;

    Layout m_layout;
};