#ifndef SLIDER
#define SLIDER

#include <SFML/Graphics.hpp>
#include <iostream>

class Slider : public sf::Drawable, public sf::Transformable
{
public:
    Slider();
    Slider(const sf::Vector2f& dimensions, const sf::Vector2f& position, const sf::Color(color1), const sf::Color(color2), const sf::Color(cursorColor), float cursorPositionInValues, const sf::Vector2i& minMaxValues);
    // ~Slider();

    sf::Uint8 getColor() const;
    void setCursor(const sf::Vector2f& mouse);
    void update(const sf::Vector2f& mouse);
    bool isActive() const;

private:
    sf::Vector2f    m_point1,
                    m_point2,
                    m_point3,
                    m_point4,
                    m_cursorPosition,
                    m_BackgroundPositionX,
                    m_values;
    sf::VertexArray m_background;
    sf::RectangleShape m_cursor;
    sf::Vector2i m_backgroundSize;
    sf::Uint8 m_color;
    bool m_clicked;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif
