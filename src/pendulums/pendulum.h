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
        void setState(std::vector<double> state);
        sf::Vector2f getOrigin() const;
        sf::VertexArray getTrace() const;
        std::vector<double> getState() const;
    protected:
        virtual std::vector<double> derivative(const std::vector<double> &currentState) = 0;
        virtual sf::Vector2f getEndPosition() const = 0;

        void updateTrace();

        sf::Vector2f origin;
        sf::VertexArray trace{sf::PrimitiveType::LineStrip};
        std::vector<double> state;
        double g = 9.81;
};