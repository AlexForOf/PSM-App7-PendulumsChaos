#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

class Pendulum 
{
    public:
        virtual ~Pendulum() = default;
        virtual void draw(sf::RenderWindow &window) = 0;
        virtual void reset(float theta, float omega) = 0;

        void clearTrace();
        void update(double dt);

        void setOrigin(sf::Vector2f origin);
        void setTrace(sf::VertexArray trace);
        void setState(std::vector<float> state);
        sf::Vector2f getOrigin() const;
        sf::VertexArray getTrace() const;
        std::vector<float> getState() const;
    protected:
        virtual std::vector<float> derivative(const std::vector<float> &currentState) = 0;
        virtual sf::Vector2f getEndPosition() const = 0;

        void updateTrace();

        sf::Vector2f origin;
        sf::VertexArray trace{sf::PrimitiveType::LineStrip};
        std::vector<float> state;
        double g = 9.81;
};