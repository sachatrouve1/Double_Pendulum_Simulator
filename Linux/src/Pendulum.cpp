/*
 * Formulas:
 * 
 * Kinematics:
 * 
 * x = horizontal position of pendulum mass
 * y = vertical position of pendulum mass
 * θ = angle of pendulum (0 = vertical downwards, counter-clockwise is positive)
 * L = length of rod (constant)
 *
 *      positions:
 *      x1 = L1 sin θ1
 *      y1 = −L1 cos θ1
 *      x2 = x1 + L2 sin θ2
 *      y2 = y1 − L2 cos θ2
 * 
 *      velocity:
 *      x1' = θ1' L1 cos θ1
 *      y1' = θ1' L1 sin θ1
 *      x2' = x1' + θ2' L2 cos θ2
 *      y2' = y1' + θ2' L2 sin θ2
 * 
 *      acceleration:
 *      x1'' = −θ1'2 L1 sin θ1 + θ1'' L1 cos θ1
 *      y1'' = θ1'2 L1 cos θ1 + θ1'' L1 sin θ1
 *      x2'' = x1'' − θ2'2 L2 sin θ2 + θ2'' L2 cos θ2
 *      y2'' = y1'' + θ2'2 L2 cos θ2 + θ2'' L2 sin θ2
 * 
 * 
 * 
 * Forces:
 * 
 * T = tension in the rod
 * m = mass of pendulum
 * g = gravitational constant
 * 
 *      m1 x1'' = −T1 sin θ1 + T2 sin θ2
 *      m1 y1'' = T1 cos θ1 − T2 cos θ2 − m1 g
 *      m2 x2'' = −T2 sin θ2
 *      m2 y2'' = T2 cos θ2 − m2 g
 * 
 * 
 * 
 * Direct Method for Finding Equations of Motion:
 * 
 *      θ1'' = −g (2 m1 + m2) sin θ1 − m2 g sin(θ1 − 2 θ2) − 2 sin(θ1 − θ2) m2 (θ2'2 L2 + θ1'2 L1 cos(θ1 − θ2)) / L1 (2 m1 + m2 − m2 cos(2 θ1 − 2 θ2))
 *      θ2'' = 2 sin(θ1 − θ2) (θ1'2 L1 (m1 + m2) + g(m1 + m2) cos θ1 + θ2'2 L2 m2 cos(θ1 − θ2)) / L2 (2 m1 + m2 − m2 cos(2 θ1 − 2 θ2))
 */

#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include "../header/Pendulum.hpp"
#include "../header/graphics.hpp"

using namespace std;

Pendulum::Pendulum()
{
}

Pendulum::Pendulum(float m1, float m2, float r1, float r2, float g, float a1, float a2)
{
    m_m1 = m1;
    m_m2 = m2;
    m_r1 = r1;
    m_r2 = r2;
    m_a1 = a1;
    m_a2 = a2;
    m_g = g;
    m_a1_v = 0.0;
    m_a2_v = 0.0;

    calculPositions();

    sf::CircleShape circleOrigin(4);
    circleOrigin.setPosition(origin.x - 4, origin.y - 4);
    circleOrigin.setFillColor(sf::Color(0, 0, 0));

    sf::CircleShape mass1(m_m1/2);
    mass1.setPosition(origin.x + m_x1 - (m_m1 / 2), origin.y + m_y1 - (m_m1 / 2));
    mass1.setFillColor(sf::Color(0, 0, 255));

    sf::CircleShape mass2(m_m2/2);
    mass2.setPosition(origin.x + m_x2 - (m_m2 / 2), origin.y + m_y2 - (m_m2 / 2));
    mass2.setFillColor(sf::Color(0, 0, 255));

    sf::Vertex rod1[2] = {
        sf::Vertex(sf::Vector2f(origin.x, origin.y)),
        sf::Vertex(sf::Vector2f(origin.x + m_x1, origin.y + m_y1))
    };

    sf::Vertex rod2[2] = {
        sf::Vertex(sf::Vector2f(origin.x + m_x1, origin.y + m_y1)),
        sf::Vertex(sf::Vector2f(origin.x + m_x2, origin.y + m_y2))
    };

    m_circleOrigin = circleOrigin;
    m_mass1 = mass1;
    m_mass2 = mass2;
    m_rod1[0] = rod1[0];
    m_rod1[1] = rod1[1];
    m_rod2[0] = rod2[0];
    m_rod2[1] = rod2[1];
}

void Pendulum::move()
{
    /*
     * θ1'' = −g (2 m1 + m2) sin θ1 − m2 g sin(θ1 − 2 θ2) − 2 sin(θ1 − θ2) m2 (θ2'2 L2 + θ1'2 L1 cos(θ1 − θ2)) / L1 (2 m1 + m2 − m2 cos(2 θ1 − 2 θ2))
     * θ2'' = 2 sin(θ1 − θ2) (θ1'2 L1 (m1 + m2) + g(m1 + m2) cos θ1 + θ2'2 L2 m2 cos(θ1 − θ2)) / L2 (2 m1 + m2 − m2 cos(2 θ1 − 2 θ2))
     */

    m_a1_a = (-m_g * (2*m_m1+m_m2) * sin(m_a1) - m_m2 * m_g * sin(m_a1-2*m_a2) - 2 * sin(m_a1-m_a2) * m_m2 * (m_a2_v*m_a2_v*m_r2+m_a1_v*m_a1_v*m_r1*cos(m_a1-m_a2))) / (m_r1 * (2*m_m1+m_m2-m_m2*cos(2*m_a1-2*m_a2)));
    m_a2_a = (2 * sin(m_a1-m_a2) * (m_a1_v * m_a1_v * m_r1 * (m_m1+m_m2) + m_g * (m_m1+m_m2) * cos(m_a1) + m_a2_v * m_a2_v * m_r2 * m_m2 * cos(m_a1-m_a2))) / (m_r2 * (2*m_m1+m_m2-m_m2*cos(2*m_a1-2*m_a2)));

    m_a1_v += m_a1_a;
    m_a2_v += m_a2_a;
    m_a1 += m_a1_v;
    m_a2 += m_a2_v;

    calculPositions();
    calculRodsPosition();

    m_mass1.setPosition(origin.x + m_x1 - (m_m1 / 2), origin.y + m_y1 - (m_m1 / 2));
    m_mass2.setPosition(origin.x + m_x2 - (m_m2 / 2), origin.y + m_y2 - (m_m2 / 2));
}

void Pendulum::longTrail(sf::Color color)
{
    m_path = {origin.x + m_x2, origin.y + m_y2};

    m_longTrail.setPrimitiveType(sf::LineStrip);
    m_longTrail.append(sf::Vertex(sf::Vector2f(m_path), sf::Color(color)));
}

void Pendulum::shortTrail(sf::Color color)
{
    m_path = {origin.x + m_x2, origin.y + m_y2};

    sf::Vertex point = sf::Vertex(sf::Vector2f(m_path), sf::Color(color));

    m_shortTrail.push_back(point);

    if (m_shortTrail.size() >= 30)
    {
       m_shortTrail.erase(m_shortTrail.begin());
    }
}

void Pendulum::drawTrail(sf::RenderWindow& window, bool isLongOrShort)
{
    if (isLongOrShort)
    {
        window.draw(m_longTrail);
    }
    else
    {
        window.draw(m_shortTrail.data(), m_shortTrail.size(), sf::PrimitiveType::LineStrip);
    }
}

void Pendulum::clearTrail()
{
    m_longTrail.clear();
    m_shortTrail.clear();
}

void Pendulum::setMass1(float mass1)
{
    m_m1 = mass1;

    calculPositions();

    m_mass1.setRadius(m_m1/2);
    m_mass1.setPosition(origin.x + m_x1 - (m_m1 / 2), origin.y + m_y1 - (m_m1 / 2));
}

void Pendulum::setMass2(float mass2)
{
    m_m2 = mass2;

    calculPositions();

    m_mass2.setRadius(m_m2/2);
    m_mass2.setPosition(origin.x + m_x2 - (m_m2 / 2), origin.y + m_y2 - (m_m2 / 2));
}

void Pendulum::setLength1(float length1)
{
    m_r1 = length1;

    calculPositions();
    calculRodsPosition();
    calculMassPosition();
}

void Pendulum::setLength2(float length2)
{
    m_r2 = length2;

    calculPositions();
    calculRodsPosition();
    calculMassPosition();
}

void Pendulum::setGravity(float gravity)
{
    m_g = gravity;
}

void Pendulum::reset()
{
    m_m1 = MASS1;
    m_m2 = MASS2;
    m_r1 = LENGTH1;
    m_r2 = LENGTH2;
    m_g = GRAVITY;
    m_a1 = ANGLE1;
    m_a2 = ANGLE2;
    m_a1_v = 0.0;
    m_a2_v = 0.0;

    calculPositions();

    m_mass1.setRadius(m_m1/2);
    m_mass2.setRadius(m_m2/2);
    
    calculMassPosition();
    calculRodsPosition();
}

void Pendulum::calculPositions()
{
    m_x1 = m_r1 * sin(m_a1),
    m_y1 = m_r1 * cos(m_a1),
    m_x2 = m_x1 + m_r2 * sin(m_a2),
    m_y2 = m_y1 + m_r2 * cos(m_a2);
}

void Pendulum::calculRodsPosition()
{
    m_rod1[1].position = sf::Vector2f(origin.x + m_x1, origin.y + m_y1);
    m_rod2[0].position = sf::Vector2f(origin.x + m_x1, origin.y + m_y1);
    m_rod2[1].position = sf::Vector2f(origin.x + m_x2, origin.y + m_y2);
}

void Pendulum::calculMassPosition()
{
    m_mass1.setPosition(origin.x + m_x1 - (m_m1 / 2), origin.y + m_y1 - (m_m1 / 2));
    m_mass2.setPosition(origin.x + m_x2 - (m_m2 / 2), origin.y + m_y2 - (m_m2 / 2));
}

void Pendulum::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.transform *= getTransform();
    states.texture = NULL;

    target.draw(m_rod1, 2, sf::Lines, states);
    target.draw(m_rod2, 2, sf::Lines, states);
    target.draw(m_circleOrigin, states);
    target.draw(m_mass1, states);
    target.draw(m_mass2, states);
}
