#ifndef BUTTON
#define BUTTON

#include <SFML/Graphics.hpp>
#include <iostream>

class Button: public sf::Drawable, public sf::Transformable
{
public:
    Button();
    Button(const char* texture_file, const sf::Vector2f& position);
    // ~Button();

    void setButtonPosition(const sf::Vector2f& position);
    void setButtonScale(const sf::Vector2f& scale);
    void setButtonSprite(const char* textureFile2);
    void changeSprite(int spriteNumber);
    bool isClicked(const sf::Vector2f& mouse);
    bool isHovered(const sf::Vector2f& mouse);

private:
    sf::Texture m_texture;
    sf::Texture m_texture2;
    sf::Sprite m_sprite;
    sf::Vector2f m_position;
    sf::Vector2f m_scale;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif