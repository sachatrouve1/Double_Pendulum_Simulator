#include <SFML/Graphics.hpp>
#include <iostream>
#include "../header/graphics.hpp"
#include "../header/Slider.hpp"

Slider::Slider()
{
}

Slider::Slider(const sf::Vector2f& dimensions, const sf::Vector2f& position, const sf::Color(color1), const sf::Color(color2), const sf::Color(cursorColor), float cursorPositionInValues, const sf::Vector2i& minMaxValues)
{
    m_point1 = position;
    m_point2 = {position.x + dimensions.x, position.y};
    m_point3 = {position.x + dimensions.x, position.y + dimensions.y};
    m_point4 = {position.x, position.y + dimensions.y};

    sf::VertexArray Background(sf::Quads, 4);
    Background[0].position = sf::Vector2f(m_point1);
    Background[1].position = sf::Vector2f(m_point2);
    Background[2].position = sf::Vector2f(m_point3);
    Background[3].position = sf::Vector2f(m_point4);
    Background[0].color = sf::Color(color1);
    Background[1].color = sf::Color(color2);
    Background[2].color = sf::Color(color2);
    Background[3].color = sf::Color(color1);

    sf::RectangleShape Cursor(sf::Vector2f(7.f, dimensions.y + 4.f));

    if (cursorPositionInValues >= minMaxValues.x && cursorPositionInValues <= minMaxValues.y)
    {
        Cursor.setPosition(cursorPositionInValues - (minMaxValues.x - position.x) - 4.f, position.y - 2.f);
        m_color = cursorPositionInValues;
    }
    else if (cursorPositionInValues < minMaxValues.x)
    {
        Cursor.setPosition(minMaxValues.x - 4.f, position.y - 2.f);
        m_color = minMaxValues.x;
    }
    else if (cursorPositionInValues > minMaxValues.y)
    {
        Cursor.setPosition(minMaxValues.y - 4.f, position.y - 2.f);
        m_color = minMaxValues.y;
    }
    
    Cursor.setFillColor(sf::Color(cursorColor));

    m_background = Background;
    m_cursor = Cursor;
    m_cursorPosition = {cursorPositionInValues, position.y - 2.f};
    m_backgroundSize = minMaxValues;
    m_BackgroundPositionX = {position.x, position.x + dimensions.x};
    m_values = {cursorPositionInValues - (minMaxValues.x - position.x), position.x + dimensions.x};
}

// Slider::~Slider()
// {
// }

sf::Uint8 Slider::getColor() const
{
    return m_color;
}

void Slider::setCursor(const sf::Vector2f& mouse)
{
    if (mouse.x >= m_BackgroundPositionX.x && mouse.x <= m_BackgroundPositionX.y)
    {
        m_cursor.setPosition(mouse.x - 4.f, m_cursorPosition.y);
        m_color = mouse.x;
    }
    else if (mouse.x > m_BackgroundPositionX.y)
    {
        m_cursor.setPosition(m_BackgroundPositionX.y - 4.f, m_cursorPosition.y);
        m_color = m_BackgroundPositionX.y;
    }
    else if (mouse.x < m_BackgroundPositionX.x)
    {
        m_cursor.setPosition(m_BackgroundPositionX.x - 4.f, m_cursorPosition.y);
        m_color = m_BackgroundPositionX.x;
    }
}

void Slider::update(const sf::Vector2f& mouse)
{    
    if (!sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        m_clicked = false;
        return;
    }
    
    if (m_cursor.getGlobalBounds().contains(mouse))
    {
        m_clicked = true;
    }
    
    if (m_clicked)
    {
        setCursor(mouse);
    }
}

bool Slider::isActive() const
{
    if (m_clicked)
    {
        return true;
    }

    return false;
}

void Slider::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();
    states.texture = NULL;
    
    target.draw(m_background, states);
    target.draw(m_cursor, states);
}
