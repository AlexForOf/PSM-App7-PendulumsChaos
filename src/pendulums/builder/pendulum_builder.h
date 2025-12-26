#pragma once
#include <vector>
#include <cmath>
#include <memory>
#include <SFML/System/Vector2.hpp>

#include "pendulums/pendulum.h"
#include "pendulums/simple/pendulum_simple.h"
#include "pendulums/complex/pendulum_complex.h"

struct BobConfig {
    float length;
    float theta;
    float mass;
    sf::Vector2f drawnPosition;
};

class PendulumBuilder {
public:
    PendulumBuilder();
    void reset();
    void setOrigin(sf::Vector2f pos);
    void addBob(sf::Vector2f mousePos, float mass);
    Pendulum* build();
    void drawPreview(sf::RenderWindow &window);

    bool isReadyForBobs() const;
    sf::Vector2f getLastPosition() const;
    size_t getBobCount() const;
    const std::vector<BobConfig>& getConfigs() const;

private:
    sf::Vector2f origin;
    sf::Vector2f currentTail;
    bool hasOrigin;
    std::vector<BobConfig> bobs;
};