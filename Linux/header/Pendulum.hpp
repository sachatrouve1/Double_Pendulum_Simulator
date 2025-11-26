#ifndef PENDULUM
#define PENDULUM

#define _USE_MATH_DEFINES
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>

#define MASS1   040.00
#define MASS2   040.00
#define LENGTH1 200.00
#define LENGTH2 200.00
#define GRAVITY 001.00
#define ANGLE1  M_PI/3
#define ANGLE2  M_PI/6
#define MASS1_STR   "040.00"
#define MASS2_STR   "040.00"
#define LENGTH1_STR "200.00"
#define LENGTH2_STR "200.00"
#define GRAVITY_STR "001.00"

class Pendulum: public sf::Drawable, public sf::Transformable
{
public:
    Pendulum();
    Pendulum(float m1, float m2, float r1, float r2, float g, float a1, float a2);

    void move();
    void longTrail(sf::Color color);
    void shortTrail(sf::Color color);
    void drawTrail(sf::RenderWindow& window, bool isLongOrShort);
    void clearTrail();
    void setMass1(float mass1);
    void setMass2(float mass2);
    void setLength1(float length1);
    void setLength2(float length2);
    void setGravity(float gravity);
    void reset();
    void calculPositions();
    void calculRodsPosition();
    void calculMassPosition();

private:
    float   m_m1,
            m_m2,
            m_r1,
            m_r2,
            m_g,
            m_a1,
            m_a2,
            m_a1_a,
            m_a2_a,
            m_a1_v,
            m_a2_v,
            m_x1,
            m_y1,
            m_x2,
            m_y2;

    sf::CircleShape m_circleOrigin;
    sf::CircleShape m_mass1;
    sf::CircleShape m_mass2;
    sf::Vertex m_rod1[2];
    sf::Vertex m_rod2[2];

    sf::Vector2f m_path;
    sf::VertexArray m_longTrail;
    std::vector<sf::Vertex> m_shortTrail;

    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif
