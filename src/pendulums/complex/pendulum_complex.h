#pragma once
#include "pendulums/pendulum.h"

class ComplexPendulum : public Pendulum
{
    public:
        ComplexPendulum();
        void init(const std::vector<float> &l, const std::vector<float> &m, const std::vector<float>& initialStates);
        void reset(float theta = (M_PI / 2.0), float omega = 0.0f) override;
        void draw(sf::RenderWindow &window) override;
    protected:
        sf::Vector2f getElbowPosition() const;
        sf::Vector2f getEndPosition() const;
        std::vector<float> derivative(const std::vector<float> &s) override;
    private:
        std::vector<float> lengths;
        std::vector<float> masses;
        float getMassSum(size_t i, size_t j, const std::vector<float> &masses);
        std::vector<float> solveLinearSystem(std::vector<std::vector<float>>& A, std::vector<float>& B);

        const float PHYS_SCALE = 100.0f;
};