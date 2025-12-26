#include "pendulums/pendulum.h"

void Pendulum::update(double dt)
{
    auto k1 = derivative(state);
        
    auto s2 = state;
    for(size_t i = 0; i < state.size(); ++i)
        s2[i] += k1[i] * dt * 0.5;
    auto k2 = derivative(s2);

    auto s3 = state;
    for(size_t i = 0; i < state.size(); ++i)
        s3[i] += k2[i] * dt * 0.5;
    auto k3 = derivative(s3);

    auto s4 = state;
    for(size_t i = 0; i < state.size(); ++i)
        s4[i] += k3[i] * dt * 0.5;
    auto k4 = derivative(s4);

    for(size_t i=0; i<state.size(); ++i) 
    {
        state[i] += (dt / 6.0) * (k1[i] + 2*k2[i] + 2*k3[i] + k4[i]);
    }

    updateTrace();
}

void Pendulum::updateTrace() {
    sf::Vector2f pos = getEndPosition();
    trace.append({{pos.x, pos.y}, sf::Color::Cyan});
    
    if(trace.getVertexCount() > 2000) {
        if(trace.getVertexCount() > 5000) trace.clear(); 
    }
}

void Pendulum::clearTrace()
{
    trace.clear();
}

void Pendulum::setOrigin(sf::Vector2f origin) 
{
    this->origin = origin;
}
void Pendulum::setTrace(sf::VertexArray trace)
{
    this->trace = trace;
}
void Pendulum::setState(std::vector<double> state)
{
    this->state = state;
}
sf::Vector2f Pendulum::getOrigin() const
{
    return origin;
}
sf::VertexArray Pendulum::getTrace() const
{
    return trace;
}
std::vector<double> Pendulum::getState() const
{
    return state;
}