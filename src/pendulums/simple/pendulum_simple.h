#pragma once
#include "pendulums/pendulum.h"

#include <cmath>

class SimplePendulum : public Pendulum {
public:
    SimplePendulum();
    void reset(float theta = (M_PI / 4.0), float omega = 0.0f) override;
    void draw(sf::RenderWindow& window) override;
    float length = 100.0f;
    float mass;

protected:
    std::vector<double> derivative(const std::vector<double>& s) override;
    sf::Vector2f getEndPosition() const override;
};