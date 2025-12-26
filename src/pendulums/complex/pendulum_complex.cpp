#include "pendulums/complex/pendulum_complex.h"

#include <cmath>

ComplexPendulum::ComplexPendulum()
{
    reset();
}

void ComplexPendulum::reset(float theta, float omega)
{
    state = {theta, omega, theta, omega}; 
    clearTrace();
}

void ComplexPendulum::draw(sf::RenderWindow &window)
{
    sf::Vector2f p1 = getElbowPosition();
    sf::Vector2f p2 = getEndPosition();

    sf::Vertex line1[] = { {origin, sf::Color::White}, {p1, sf::Color::White} };
    window.draw(line1, 2, sf::PrimitiveType::Lines);

    sf::Vertex line2[] = { {p1, sf::Color::White}, {p2, sf::Color::White} };
    window.draw(line2, 2, sf::PrimitiveType::Lines);

    sf::CircleShape b1(m1); b1.setOrigin({m1, m1}); b1.setPosition({p1.x, p1.y}); b1.setFillColor(sf::Color::Blue);
    window.draw(b1);

    sf::CircleShape b2(m2); b2.setOrigin({m2, m2}); b2.setPosition({p2.x, p2.y}); b2.setFillColor(sf::Color::Red);
    window.draw(b2);

    window.draw(trace);
}

sf::Vector2f ComplexPendulum::getElbowPosition() const
{
    return {
        origin.x + (float)(L1 * std::sin(state[0])),
        origin.y + (float)(L1 * std::cos(state[0]))
    };
}

sf::Vector2f ComplexPendulum::getEndPosition() const
{
    sf::Vector2f p1 = getElbowPosition();
    return {
        p1.x + (float)(L2 * std::sin(state[2])),
        p1.y + (float)(L2 * std::cos(state[2]))
    };
}

std::vector<double> ComplexPendulum::derivative(const std::vector<double> &s)
{
    double t1 = s[0], w1 = s[1];
    double t2 = s[2], w2 = s[3];

    double l1 = L1 / 100.0; 
    double l2 = L2 / 100.0;

    double dt = t1 - t2;
    double den = 2*m1 + m2 - m2 * std::cos(2*t1 - 2*t2);

    double num1 = -g * (2*m1 + m2) * std::sin(t1);
    double num2 = -m2 * g * std::sin(t1 - 2*t2);
    double num3 = -2 * std::sin(dt) * m2 * (w2*w2*l2 + w1*w1*l1 * std::cos(dt));
    double a1 = (num1 + num2 + num3) / (l1 * den);

    double num4 = 2 * std::sin(dt) * (w1*w1*l1 * (m1 + m2) + g * (m1 + m2) * std::cos(t1) + w2*w2*l2 * m2 * std::cos(dt));
    double a2 = num4 / (l2 * den);

    return {w1, a1, w2, a2};
}