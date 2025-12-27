#pragma once
#include "pendulums/pendulum.h"

class ComplexPendulum : public Pendulum
{
    public:
        ComplexPendulum();
        void reset(float theta = (M_PI / 2.0), float omega = 0.0f) override;
        void draw(sf::RenderWindow &window) override;
        float L1 = 250.0;
        float L2 = 150.0;
        float m1 = 10.0;
        float m2 = 20.0;
    protected:
        sf::Vector2f getElbowPosition() const;
        sf::Vector2f getEndPosition() const;
        std::vector<float> derivative(const std::vector<float> &s) override;
    private:
        float getMassSum(size_t j, size_t k, const std::vector<float> &masses);
};