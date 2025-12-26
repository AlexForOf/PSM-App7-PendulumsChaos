#include "pendulums/simple/pendulum_simple.h"

SimplePendulum::SimplePendulum()
{
    reset();
}

void SimplePendulum::reset(float theta, float omega)
{
    state = {theta, omega};
    clearTrace();
}

void SimplePendulum::draw(sf::RenderWindow& window)
{
    sf::Vector2f endPos = getEndPosition();

    sf::Vertex line[] = {
        {{origin.x, origin.y}, sf::Color::White},
        {{endPos.x, endPos.y}, sf::Color::White}
    };
    window.draw(line, 2, sf::PrimitiveType::Lines);

    sf::CircleShape bob(mass);
    bob.setOrigin({mass, mass});
    bob.setPosition(endPos);
    bob.setFillColor(sf::Color::Red);
    window.draw(bob);

    window.draw(trace);
}

std::vector<double> SimplePendulum::derivative(const std::vector<double>& s)
{
    double theta = s[0];
    double omega = s[1];

    double dTheta = omega;
    double dOmega = -(g / (length/100.0)) * std::sin(theta);

    return {dTheta, dOmega};
}

sf::Vector2f SimplePendulum::getEndPosition() const
{
    float x = origin.x + length * std::sin(state[0]);
    float y = origin.y + length * std::cos(state[0]);
    return {x, y};
}
