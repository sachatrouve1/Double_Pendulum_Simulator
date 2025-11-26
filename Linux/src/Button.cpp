#include <SFML/Graphics.hpp>
#include <iostream>
#include "../header/graphics.hpp"
#include "../header/Button.hpp"
using namespace std;

Button::Button()
{
}

Button::Button(const char* texture_file, const sf::Vector2f& position)
{
    m_position = position;
    m_scale = {1, 1};

    m_texture.loadFromFile(texture_file);
    m_texture.setSmooth(true);
    m_sprite.setTexture(m_texture);
    m_sprite.setPosition(m_position);
    m_sprite.setScale(m_scale);
}

// Button::~Button()
// {
// }

void Button::setButtonPosition(const sf::Vector2f& position)
{
    m_position = position;
    m_sprite.setPosition(m_position);
}

void Button::setButtonScale(const sf::Vector2f& scale)
{
    m_scale = scale;
    m_sprite.setScale(m_scale);
}

void Button::setButtonSprite(const char* textureFile2)
{
    m_texture2.loadFromFile(textureFile2);
    m_texture2.setSmooth(true);
}

void Button::changeSprite(int spriteNumber)
{
    switch (spriteNumber)
    {
        case 1:
            m_sprite.setTexture(m_texture);
            break;

        case 2:
            m_sprite.setTexture(m_texture2);
            break;

        default:
            break;
    }

    m_sprite.setPosition(m_position);
    m_sprite.setScale(m_scale);
}

bool Button::isClicked(const sf::Vector2f& mouse)
{
    if (m_sprite.getGlobalBounds().contains(mouse))
    {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            return true;
        }
    }

    return false;
}

bool Button::isHovered(const sf::Vector2f& mouse)
{
    if (m_sprite.getGlobalBounds().contains(mouse))
    {
        return true;
    }

    return false;
}

void Button::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();
    states.texture = &m_texture;
    
    target.draw(m_sprite, states);
}
