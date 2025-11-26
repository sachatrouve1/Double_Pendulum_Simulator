#ifndef GRAPHICS
#define GRAPHICS

#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <windows.h>
#include <time.h>

struct coord
{
    float x;
    float y;

    coord() : x(0), y(0)
    {}
    coord(float x, float y) : x(x), y(y)
    {}
};

const coord screen
{
    (float) sf::VideoMode::getDesktopMode().width,
    (float) sf::VideoMode::getDesktopMode().height
};

#define MENU_X  250.f
#define MENU_Y  screen.y
const coord origin = {(screen.x + MENU_X) / 2, (screen.y / 2) - 125};

void draw();
sf::Vector2f getMousePosition(sf::RenderWindow &window);

#endif
