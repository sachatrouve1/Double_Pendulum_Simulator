#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <string>
#include "../header/graphics.hpp"
#include "../header/Textbox.hpp"

using namespace std;

#define MAX_LENGTH 6

Textbox::Textbox()
{
}

Textbox::Textbox(sf::Color backgroundColor1, sf::Color textColor, int textSize, std::string textValue, sf::Font font, sf::Vector2f position)
{
    m_textStr = textValue;
    m_font = font;
    m_textSize = textSize;
    m_textColor = textColor;

    m_text.setFont(m_font);
    m_text.setString(m_textStr);
    m_text.setCharacterSize(m_textSize);
    m_text.setFillColor(m_textColor);

    m_textDimension = {m_text.getLocalBounds().width, m_text.getLocalBounds().height};
    m_backgroundDimension = {m_textDimension.x + 10.f, m_textDimension.y + 10.f};

    sf::RectangleShape background(sf::Vector2f(m_textDimension.x + 10.f, m_textDimension.y + 10.f));
    background.setPosition(position.x, position.y);
    background.setFillColor(backgroundColor1);

    m_text.setPosition(position.x + (((m_textDimension.x + 10.f) / 2.f) - (m_textDimension.x / 2.f)), position.y - 1.f);

    m_background = background;
    m_backgroundPositionY = m_background.getPosition().y;
    m_value = textValue.c_str();

    const sf::Keyboard::Key inputKeys[11][2] = {
        {sf::Keyboard::Key::Period,},
        {sf::Keyboard::Key::Num0, sf::Keyboard::Key::Numpad0},
        {sf::Keyboard::Key::Num1, sf::Keyboard::Key::Numpad1},
        {sf::Keyboard::Key::Num2, sf::Keyboard::Key::Numpad2},
        {sf::Keyboard::Key::Num3, sf::Keyboard::Key::Numpad3},
        {sf::Keyboard::Key::Num4, sf::Keyboard::Key::Numpad4},
        {sf::Keyboard::Key::Num5, sf::Keyboard::Key::Numpad5},
        {sf::Keyboard::Key::Num6, sf::Keyboard::Key::Numpad6},
        {sf::Keyboard::Key::Num7, sf::Keyboard::Key::Numpad7},
        {sf::Keyboard::Key::Num8, sf::Keyboard::Key::Numpad8},
        {sf::Keyboard::Key::Num9, sf::Keyboard::Key::Numpad9}
    };

    for (int i = 0; i < 11; i++)
    {
        for (int c = 0; c < 2; c++)
        {
            m_inputKeys[i][c] = inputKeys[i][c];
        }
    }

    string alphaCharInput[11] = {".", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

    for (int i = 0; i < 11; i++)
    {
        m_alphaCharInput[i] = alphaCharInput[i];
    }

    m_characterPxLength = m_text.findCharacterPos(1).x - m_text.findCharacterPos(0).x;    
}

bool Textbox::isClicked(sf::Vector2f mouse)
{
    if (m_background.getGlobalBounds().contains(mouse))
    {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            return true;
        }
    }
    return false;
}

void Textbox::update(sf::Color backgroundColor2)
{
    m_backgroundColor = backgroundColor2;

    m_background.setFillColor(m_backgroundColor);
}

void Textbox::setCursor(sf::Vector2f mouse, sf::Color cursorColor)
{
    m_textLength = m_textStr.length();

    sf::VertexArray cursor(sf::Lines, 2);
    cursor[0].color = sf::Color(cursorColor);
    cursor[1].color = sf::Color(cursorColor);

    for (int i = 0; i < m_textLength; i++)
    {
        m_characterPosition[i] = m_text.findCharacterPos(i);
    }

    if (mouse.x < m_characterPosition[0].x)
    {
        cursor[0].position = sf::Vector2f(m_characterPosition[0].x, m_backgroundPositionY + 1.f);
        cursor[1].position = sf::Vector2f(m_characterPosition[0].x, m_backgroundPositionY + m_backgroundDimension.y - 1.f);
    }
    else if (mouse.x > m_characterPosition[m_textLength-1].x)
    {
        cursor[0].position = sf::Vector2f(m_characterPosition[m_textLength-1].x, m_backgroundPositionY + 1.f);
        cursor[1].position = sf::Vector2f(m_characterPosition[m_textLength-1].x, m_backgroundPositionY + m_backgroundDimension.y - 1.f);
    }

    for (int i = 0; i < m_textLength; i++)
    {
        if (mouse.x >= m_characterPosition[i].x && mouse.x <= m_characterPosition[i].x + (m_characterPosition[1].x - m_characterPosition[0].x) / 2)
        {
            cursor[0].position = sf::Vector2f(m_characterPosition[i].x, m_backgroundPositionY + 1.f);
            cursor[1].position = sf::Vector2f(m_characterPosition[i].x, m_backgroundPositionY + m_backgroundDimension.y - 1.f);
            m_stringIndex = i;
        }

        else if (mouse.x > m_characterPosition[i].x + 5.f && mouse.x < m_characterPosition[i].x + (m_characterPosition[1].x - m_characterPosition[0].x))
        {
            cursor[0].position = sf::Vector2f(m_characterPosition[i].x + (m_characterPosition[1].x - m_characterPosition[0].x), m_backgroundPositionY + 1.f);
            cursor[1].position = sf::Vector2f(m_characterPosition[i].x + (m_characterPosition[1].x - m_characterPosition[0].x), m_backgroundPositionY + m_backgroundDimension.y - 1.f);
            m_stringIndex = i + 1;
        }
    }
    m_cursor = cursor;
}

void Textbox::enterText()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Delete))
    {
        if (m_cursor[0].position.x <= m_characterPosition[m_textLength-1].x)
        {
            m_textStr.erase(m_stringIndex, 1);
            m_text.setString(m_textStr);
            m_textLength = m_textStr.length();
        }
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace))
    {
        if (m_cursor[0].position.x > m_characterPosition[0].x)
        {
            m_textStr.erase(m_stringIndex-1, 1);
            m_text.setString(m_textStr);
            m_cursor[0].position.x -= m_characterPxLength;
            m_cursor[1].position.x -= m_characterPxLength;
            m_stringIndex--;
            m_textLength = m_textStr.length();
        }
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        if (m_cursor[0].position.x > m_characterPosition[0].x)
        {
            m_cursor[0].position.x -= m_characterPxLength;
            m_cursor[1].position.x -= m_characterPxLength;
            m_stringIndex--;
        }
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        if (m_cursor[0].position.x <= m_characterPosition[m_textLength-1].x)
        {
            m_cursor[0].position.x += m_characterPxLength;
            m_cursor[1].position.x += m_characterPxLength;
            m_stringIndex++;
        }
    }
    else
    {
        for (int i = 0; i < 11; i++)
        {
            for (int c = 0; c < 2; c++)
            {
                if (sf::Keyboard::isKeyPressed(m_inputKeys[i][c]))
                {
                    if (m_textLength < MAX_LENGTH)
                    {
                        m_textStr.insert(m_stringIndex, m_alphaCharInput[i]);
                        m_text.setString(m_textStr);
                        m_cursor[0].position.x += m_characterPxLength;
                        m_cursor[1].position.x += m_characterPxLength;
                        m_stringIndex++;
                        m_textLength = m_textStr.length();
                    }
                }
            }
        }
    }
}

void Textbox::inputCorrection()
{
    while (m_textLength < 3)
    {
        m_textStr.insert(0, "0");
        m_textLength = m_textStr.length();
    }

    if (m_textStr.find('.') > MAX_LENGTH || m_textStr.find('.') < 0)
    {
        if (m_textLength > MAX_LENGTH)
        {
            m_textStr.pop_back();
            m_textLength = m_textStr.length();
        }
        else
        {
            m_textStr.insert(3, ".");
            m_textLength = m_textStr.length();
        }
    }

    while (m_textStr.find_first_of('.') != m_textStr.find_last_of('.'))
    {
        m_textStr.replace(m_textStr.find_last_of('.'), 1, "");
        m_textLength = m_textStr.length();
    }

    while (m_textStr.find_first_of('.') != 3)
    {
        if (m_textStr.find_first_of('.') < 3)
        {
            m_textStr.insert(0, "0");
            m_textLength = m_textStr.length();
        }
        else
        {
            m_textStr.replace(0, 1, "");
            m_textLength = m_textStr.length();
        }
    }

    while (m_textLength < MAX_LENGTH)
    {
        m_textStr += "0";
        m_textLength = m_textStr.length();
    }

    while (m_textLength > MAX_LENGTH)
    {
        m_textStr.pop_back();
        m_textLength = m_textStr.length();
    }
    m_text.setString(m_textStr);
}

sf::VertexArray Textbox::getCursor() const
{
    return m_cursor;
}

float Textbox::getValue()
{
    return stoi(m_textStr);
}

void Textbox::resetValue(std::string value)
{
    m_textStr = value;
    m_text.setString(m_textStr);
}

void Textbox::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();
    states.texture = NULL;
    
    target.draw(m_background, states);
    target.draw(m_text, states);
}
