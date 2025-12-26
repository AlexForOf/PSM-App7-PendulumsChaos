#include "pendulums/builder/pendulum_builder.h"
#include "pendulum_builder.h"

PendulumBuilder::PendulumBuilder()
{
    reset();
}

void PendulumBuilder::reset()
{
    bobs.clear();
    origin = {0, 0};
    hasOrigin = false;
    currentTail = {0, 0};
}

void PendulumBuilder::setOrigin(sf::Vector2f pos)
{
    origin = pos;
    currentTail = pos;
    hasOrigin = true;
}

void PendulumBuilder::addBob(sf::Vector2f mousePos, float mass) {
    if (!hasOrigin) return;

    sf::Vector2f diff = mousePos - currentTail;
    
    float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    float theta = std::atan2(diff.x, diff.y); 

    bobs.push_back({length, theta, mass, mousePos});
    
    currentTail = mousePos; 
}

Pendulum* PendulumBuilder::build() {
    if (bobs.empty()) return nullptr;

    if (bobs.size() == 1) {
        auto* p = new SimplePendulum();
        p->setOrigin(origin);
        p->length = bobs[0].length;
        p->mass = bobs[0].mass;
        p->reset(bobs[0].theta, 0.0);
        return p;
    }
    else if (bobs.size() == 2) {
        auto* p = new ComplexPendulum();
        p->setOrigin(origin);
        p->L1 = bobs[0].length; 
        p->m1 = bobs[0].mass;
        p->L2 = bobs[1].length; 
        p->m2 = bobs[1].mass;
        
        p->setState({bobs[0].theta, 0.0, bobs[1].theta, 0.0}); 
        p->clearTrace();
        return p;
    }
    
    // else if (m_bobs.size() > 2) { return new NPendulum(m_origin, m_bobs); }

    return nullptr;
}

void PendulumBuilder::drawPreview(sf::RenderWindow &window)
{
    if(!hasOrigin) return;

    float radius = 6.0f;
    sf::CircleShape originDot(radius, radius);
    originDot.setOrigin({radius,radius});
    originDot.setPosition(origin);
    originDot.setFillColor(sf::Color::Green);
    window.draw(originDot);

    sf::Vector2f prevPos = origin;

    for(const auto &bob: bobs)
    {
        sf::Vertex line[]
        {
            sf::Vertex({{prevPos.x, prevPos.y}, sf::Color::White}),
            sf::Vertex({{bob.drawnPosition.x, bob.drawnPosition.y}, sf::Color::White})
        };
        window.draw(line, 2, sf::PrimitiveType::Lines);

        sf::CircleShape bobVisual(bob.mass);
        bobVisual.setOrigin({bob.mass, bob.mass});
        bobVisual.setPosition(bob.drawnPosition);
        bobVisual.setFillColor(sf::Color::Yellow);
        window.draw(bobVisual);

        prevPos = bob.drawnPosition;
    }
}

bool PendulumBuilder::isReadyForBobs() const { return hasOrigin; }
sf::Vector2f PendulumBuilder::getLastPosition() const { return currentTail; }
size_t PendulumBuilder::getBobCount() const { return bobs.size(); }
const std::vector<BobConfig>& PendulumBuilder::getConfigs() const { return bobs; }