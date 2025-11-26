#ifndef TEXTBOX
#define TEXTBOX

#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>

class Textbox : public sf::Drawable, public sf::Transformable
{
public:
    Textbox();
    Textbox(sf::Color backgroundColor1, sf::Color textColor, int textSize, std::string textValue, sf::Font font, sf::Vector2f position);
    // ~Textbox();

    bool isClicked(sf::Vector2f mouse);
    void update(sf::Color backgroundColor2);
    void setCursor(sf::Vector2f mouse, sf::Color cursorColor = {0, 255, 255});
    void enterText();
    void inputCorrection();
    sf::VertexArray getCursor() const;
    float getValue();
    void resetValue(std::string value);

private:
    sf::RectangleShape m_background;
    std::string m_textStr;
    sf::Text m_text;
    sf::Vector2f m_textDimension;
    sf::Vector2f m_backgroundDimension;
    float m_backgroundPositionY;
    const char* m_value;
    sf::Color m_backgroundColor;
    sf::VertexArray m_cursor;
    sf::Vector2f m_cursorPosition[2];
    float m_characterPxLength;
    size_t m_textLength;
    sf::Vector2f m_characterPosition[6];
    unsigned int m_stringIndex;
    sf::Keyboard::Key m_inputKeys[11][2];
    std::string m_alphaCharInput[11];
    bool m_active;
    sf::Font m_font;
    int m_textSize;
    sf::Color m_textColor;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif
