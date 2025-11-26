//* Commpilation commands
// windres ../build/build_double_pendulum_simulator.rc -O coff -o ../build/build_double_pendulum_simulator.res
// g++ *.cpp ../build/build_double_pendulum_simulator.res -o double_pendulum_simulator.exe -Iinclude -Llib -lsfml-graphics -lsfml-window -lsfml-system -lopengl32 -lwinmm -lgdi32 -static-libstdc++ -static-libgcc

#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <windows.h>
#include <time.h>
#include <SFML/Graphics.hpp>
#include "../header/main.hpp"
#include "../header/graphics.hpp"
#include "../header/Button.hpp"
#include "../header/Slider.hpp"
#include "../header/Textbox.hpp"
#include "../header/Pendulum.hpp"

using namespace std;

#define ANTIALIASING 8

void draw()
{
    sf::ContextSettings settings;
    settings.antialiasingLevel = ANTIALIASING;

    sf::RenderWindow window(sf::VideoMode(screen.x-5, screen.y-75), "Double Pendulum Simulator", sf::Style::Default, settings);
    
    window.setVerticalSyncEnabled(true);

    sf::RectangleShape backgroundMenu(sf::Vector2f(MENU_X, MENU_Y));
    backgroundMenu.setPosition(0.f, 0.f);
    backgroundMenu.setFillColor(sf::Color(32, 34, 37));

    sf::Texture imageSettings;
    imageSettings.loadFromFile("../ressources/settings_neon3.png");
    imageSettings.setSmooth(true);

    sf::Sprite spriteSettings;
    spriteSettings.setTexture(imageSettings);
    spriteSettings.setPosition(0.f, 0.f);
    spriteSettings.setPosition(MENU_X/2-spriteSettings.getTexture()->getSize().x/2.f, 10.f);

    sf::Font digitalSansFont;
    digitalSansFont.loadFromFile("../ressources/digital_sans_ef_medium.ttf");

    sf::Text textPendulumSettings;
    textPendulumSettings.setFont(digitalSansFont);
    textPendulumSettings.setString("Mass 1:\n\nMass 2:\n\nLength 1:\n\nLength 2:\n\nGravity:\n\n\n\nTrail");
    textPendulumSettings.setCharacterSize(18);
    textPendulumSettings.setFillColor(sf::Color(255, 255, 255));
    textPendulumSettings.setPosition(10.f, 100.f);

    sf::Text textGraphicSettings;
    textGraphicSettings.setFont(digitalSansFont);
    textGraphicSettings.setString("\n\nV-Sync:");
    textGraphicSettings.setCharacterSize(18);
    textGraphicSettings.setFillColor(sf::Color(255, 255, 255));
    textGraphicSettings.setPosition(10.f, screen.y - 165.f);

    Button  vsync("../ressources/vsync_on.png", {75, MENU_Y - 124}),
            reset("../ressources/reset.png", {10, 10}),
            trail("../ressources/button_off.png", {57, 358}),
            shortTrail("../ressources/button_off.png", {57, 404}),
            longTrail("../ressources/button_on.png", {57, 382});

    vsync.setButtonSprite("../ressources/vsync_off.png");
    reset.setButtonSprite("../ressources/reset2.png");
    trail.setButtonSprite("../ressources/button_on.png");
    shortTrail.setButtonSprite("../ressources/button_on.png");
    longTrail.setButtonSprite("../ressources/button_off.png");

    bool    vsyncCounter = false,
            trailCounter = true;

    sf::Text trailText;
    trailText.setFont(digitalSansFont);
    trailText.setString("long\nshort");
    trailText.setCharacterSize(18);
    trailText.setFillColor(sf::Color(255, 255, 255));
    trailText.setPosition(10.f, 377.f);

    sf::Text trailText2;
    trailText2.setFont(digitalSansFont);
    trailText2.setString("color:\nR\nG\nB");
    trailText2.setCharacterSize(18);
    trailText2.setFillColor(sf::Color(255, 255, 255));
    trailText2.setPosition(10.f, 423.f);
    
    sf::Text FPS;
    FPS.setFont(digitalSansFont);
    FPS.setCharacterSize(13);
    FPS.setFillColor(sf::Color(255, 255, 255));
    FPS.setPosition(screen.x - 70.f, 10.f);

    time_t start, end;
    start = time(0);

    sf::Vector2f mouse;
    sf::Clock clock;

    sf::RectangleShape squareTrailColor(sf::Vector2f(15, 15));
    squareTrailColor.setPosition(57.f, 428.f);

    Slider  redSlider({210.f, 5.f}, {30.f, 454.f}, {32, 34, 37}, {255, 0, 0}, {255, 140, 140}, 255, {45, 255}),
            greenSlider({210.f, 5.f}, {30.f, 475.f}, {32, 34, 37}, {0, 255, 0}, {183, 255, 180}, 155, {45, 255}),
            blueSlider({210.f, 5.f}, {30.f, 496.f}, {32, 34, 37}, {0, 0, 255}, {112, 196, 255}, 45, {45, 255});

    bool    redSliderActive = false,
            greenSliderActive = false,
            blueSliderActive = false;

    sf::Font consolas;
    consolas.loadFromFile("../ressources/consolas.ttf");

    Textbox mass1Textbox({0, 0, 0}, {255, 255, 255}, 18, "040.00", consolas, {78.f, 101.f}),
            mass2Textbox({0, 0, 0}, {255, 255, 255}, 18, "040.00", consolas, {78.f, 143.f}),
            length1Textbox({0, 0, 0}, {255, 255, 255}, 18, "200.00", consolas, {89.f, 185.f}),
            length2Textbox({0, 0, 0}, {255, 255, 255}, 18, "200.00", consolas, {89.f, 227.f}),
            gravityTextbox({0, 0, 0}, {255, 255, 255}, 18, "001.00", consolas, {75.f, 269.f});

    float mass1;
    float mass2;
    float length1;
    float length2;
    float gravity;

    bool mass1TextboxActive = false;
    bool mass2TextboxActive = false;
    bool length1TextboxActive = false;
    bool length2TextboxActive = false;
    bool gravityTextboxActive = false;
    
    bool mass1TextboxClicked = false;
    bool mass2TextboxClicked = false;
    bool length1TextboxClicked = false;
    bool length2TextboxClicked = false;
    bool gravityTextboxClicked = false;

    bool enterPressed = false;

    time_t current_time, clockStart;

    Pendulum pendulum(MASS1, MASS2, LENGTH1, LENGTH2, GRAVITY, ANGLE1, ANGLE2);

    bool isPaused = true;

    sf::Color trailColor;

    bool trailLongShort = true;

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            switch(event.type)
            {
            case sf::Event::Closed:
                window.close();
                break;

            case sf::Event::MouseButtonPressed:
                //? VSYNC BUTTON

                if (vsync.isClicked(mouse))
                {
                    if (vsyncCounter)
                    {
                        vsync.changeSprite(1);
                        window.setFramerateLimit(0);
                        window.setVerticalSyncEnabled(true);
                    }
                    else
                    {
                        vsync.changeSprite(2);
                        window.setVerticalSyncEnabled(false);
                        window.setFramerateLimit(60);
                    }
                    vsyncCounter = !vsyncCounter;
                }

                //? RESET BUTTON

                if (reset.isClicked(mouse))
                {
                    mass1Textbox.resetValue(MASS1_STR);
                    mass2Textbox.resetValue(MASS2_STR);
                    length1Textbox.resetValue(LENGTH1_STR);
                    length2Textbox.resetValue(LENGTH2_STR);
                    gravityTextbox.resetValue(GRAVITY_STR);
                    pendulum.reset();
                    isPaused = true;
                }

                //? TRAIL BUTTON

                if (trail.isClicked(mouse))
                {
                    if (trailCounter)
                    {
                        trail.changeSprite(2);
                    }
                    else
                    {
                        trail.changeSprite(1);
                    }
                    trailCounter = !trailCounter;
                }

                //? Textboxes

                if (mass1Textbox.isClicked(mouse))
                {
                    mass1Textbox.update({75, 75, 75});
                    mass1Textbox.setCursor(mouse);
                    mass1TextboxActive = true;
                }
                else if (!mass1Textbox.isClicked(mouse) && mass1TextboxActive)
                {
                    mass1Textbox.update({0, 0, 0});
                    mass1TextboxClicked = true;
                }

                if (mass2Textbox.isClicked(mouse))
                {
                    mass2Textbox.update({75, 75, 75});
                    mass2Textbox.setCursor(mouse);
                    mass2TextboxActive = true;
                }
                else if (!mass2Textbox.isClicked(mouse) && mass2TextboxActive)
                {
                    mass2Textbox.update({0, 0, 0});
                    mass2TextboxClicked = true;
                }

                if (length1Textbox.isClicked(mouse))
                {
                    length1Textbox.update({75, 75, 75});
                    length1Textbox.setCursor(mouse);
                    length1TextboxActive = true;
                }
                else if (!length1Textbox.isClicked(mouse) && length1TextboxActive)
                {
                    length1Textbox.update({0, 0, 0});
                    length1TextboxClicked = true;
                }

                if (length2Textbox.isClicked(mouse))
                {
                    length2Textbox.update({75, 75, 75});
                    length2Textbox.setCursor(mouse);
                    length2TextboxActive = true;
                }
                else if (!length2Textbox.isClicked(mouse) && length2TextboxActive)
                {
                    length2Textbox.update({0, 0, 0});
                    length2TextboxClicked = true;
                }

                if (gravityTextbox.isClicked(mouse))
                {
                    gravityTextbox.update({75, 75, 75});
                    gravityTextbox.setCursor(mouse);
                    gravityTextboxActive = true;
                }
                else if (!gravityTextbox.isClicked(mouse) && gravityTextboxActive)
                {
                    gravityTextbox.update({0, 0, 0});
                    gravityTextboxClicked = true;
                }
                break;

            case sf::Event::MouseMoved:
                if (reset.isHovered(mouse))
                {
                    reset.changeSprite(2);
                }
                else
                {
                    reset.changeSprite(1);
                }
                break;

            case sf::Event::KeyPressed:
                if (mass1TextboxActive)
                {
                    mass1Textbox.enterText();
                }
                else if (mass2TextboxActive)
                {
                    mass2Textbox.enterText();
                }
                else if (length1TextboxActive)
                {
                    length1Textbox.enterText();
                }
                else if (length2TextboxActive)
                {
                    length2Textbox.enterText();
                }
                else if (gravityTextboxActive)
                {
                    gravityTextbox.enterText();
                }

                switch (event.key.code)
                {
                case sf::Keyboard::Space:
                    isPaused = !isPaused;
                    break;
                
                case sf::Keyboard::Enter:
                    enterPressed = true;
                    break;
                
                default:
                    break;
                }

            default:
                break;
            }
        }

        // show FPS
        current_time = time(NULL);
        clockStart = current_time;
        float currentTime = clock.restart().asSeconds();
        int fpsFloat = 1 / (currentTime);
        string fps = "FPS: " + to_string(fpsFloat);
        FPS.setString(fps);

        mouse = getMousePosition(window);

        //? Red Slider

        if (!greenSliderActive && !blueSliderActive)
        {
            redSlider.update(mouse);
            if (redSlider.isActive())
            {
                redSliderActive = true;
            }
            else if (!redSlider.isActive())
            {
                redSliderActive = false;
            }
        }

        //? Green Slider

        if (!redSliderActive && !blueSliderActive)
        {
            greenSlider.update(mouse);
            if (greenSlider.isActive())
            {
                greenSliderActive = true;
            }
            else if (!greenSlider.isActive())
            {
                greenSliderActive = false;
            }
        }

        //? Blue Slider

        if (!redSliderActive && !greenSliderActive)
        {
            blueSlider.update(mouse);
            if (blueSlider.isActive())
            {
                blueSliderActive = true;
            }
            else if (!blueSlider.isActive())
            {
                blueSliderActive = false;
            }
        }


        //? Textboxes
        if ((mass1TextboxActive && enterPressed) || (mass1TextboxActive && mass1TextboxClicked))
        {
            mass1Textbox.update({0, 0, 0});
            mass1TextboxActive = false;
            mass1TextboxClicked = false;
            enterPressed = false;
            mass1Textbox.inputCorrection();
            mass1 = mass1Textbox.getValue();
            pendulum.setMass1(mass1);
        }
        else if ((mass2TextboxActive && enterPressed) || (mass2TextboxActive && mass2TextboxClicked))
        {
            mass2Textbox.update({0, 0, 0});
            mass2TextboxActive = false;
            mass2TextboxClicked = false;
            enterPressed = false;
            mass2Textbox.inputCorrection();
            mass2 = mass2Textbox.getValue();
            pendulum.setMass2(mass2);
        }
        else if ((length1TextboxActive && enterPressed) || (length1TextboxActive && length1TextboxClicked))
        {
            length1Textbox.update({0, 0, 0});
            length1TextboxActive = false;
            length1TextboxClicked = false;
            enterPressed = false;
            length1Textbox.inputCorrection();
            length1 = length1Textbox.getValue();
            pendulum.setLength1(length1);
        }
        else if ((length2TextboxActive && enterPressed) || (length2TextboxActive && length2TextboxClicked))
        {
            length2Textbox.update({0, 0, 0});
            length2TextboxActive = false;
            length2TextboxClicked = false;
            enterPressed = false;
            length2Textbox.inputCorrection();
            length2 = length2Textbox.getValue();
            pendulum.setLength2(length2);
        }
        else if ((gravityTextboxActive && enterPressed) || (gravityTextboxActive && gravityTextboxClicked))
        {
            gravityTextbox.update({0, 0, 0});
            gravityTextboxActive = false;
            gravityTextboxClicked = false;
            enterPressed = false;
            gravityTextbox.inputCorrection();
            gravity = gravityTextbox.getValue();
            pendulum.setGravity(gravity);
        }


        window.setPosition(sf::Vector2i(0, 0));
        window.clear(sf::Color(54, 57, 63));
        window.draw(backgroundMenu);
        window.draw(FPS);
        window.draw(spriteSettings);
        window.draw(textPendulumSettings);
        window.draw(textGraphicSettings);
        window.draw(vsync);
        window.draw(reset);
        window.draw(trail);
        window.draw(mass1Textbox);
        window.draw(mass2Textbox);
        window.draw(length1Textbox);
        window.draw(length2Textbox);
        window.draw(gravityTextbox);

        if (!trailCounter)
        {
            if (shortTrail.isClicked(mouse))
            {
                longTrail.changeSprite(2);
                shortTrail.changeSprite(2);
                pendulum.clearTrail();
                trailLongShort = false;
            }
            else if (longTrail.isClicked(mouse))
            {
                longTrail.changeSprite(1);
                shortTrail.changeSprite(1);
                pendulum.clearTrail();
                trailLongShort = true;
            }

            if (trailLongShort)
            {
                if (!isPaused)
                {
                    pendulum.longTrail(trailColor);
                }
                pendulum.drawTrail(window, 1);
            }
            else
            {
                if (!isPaused)
                {
                    pendulum.shortTrail(trailColor);
                }
                pendulum.drawTrail(window, 0);
            }


            trailColor = {redSlider.getColor(), greenSlider.getColor(), blueSlider.getColor()};
            squareTrailColor.setFillColor(sf::Color(redSlider.getColor(), greenSlider.getColor(), blueSlider.getColor()));

            window.draw(trailText);
            window.draw(trailText2);
            window.draw(shortTrail);
            window.draw(longTrail);
            window.draw(redSlider);
            window.draw(greenSlider);
            window.draw(blueSlider);
            window.draw(squareTrailColor);
        }
        else
        {
            pendulum.clearTrail();;
        }

        if (mass1TextboxActive)
        {
            window.draw(mass1Textbox.getCursor());
        }
        if (mass2TextboxActive)
        {
            window.draw(mass2Textbox.getCursor());
        }
        if (length1TextboxActive)
        {
            window.draw(length1Textbox.getCursor());
        }
        if (length2TextboxActive)
        {
            window.draw(length2Textbox.getCursor());
        }
        if (gravityTextboxActive)
        {
            window.draw(gravityTextbox.getCursor());
        }

        if (!isPaused)
        {
            pendulum.move();
        }
        window.draw(pendulum);

        window.display();
    }
}

sf::Vector2f getMousePosition(sf::RenderWindow &window)
{
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    return mouse;
}
