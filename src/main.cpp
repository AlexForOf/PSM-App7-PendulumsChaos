#include <SFML/Graphics.hpp>
#include <iostream>
#include "pendulums/builder/pendulum_builder.h"

enum class AppState {
    SETUP_ORIGIN,
    SETUP_BOBS,
    CONFIGURING_BOB,
    RUNNING
};

struct TempValues
{
    sf::Vector2f mousePos;
    sf::Vector2f lockedPos;
    float currentMass = 20.0f;
};

void defineActionState(
    const sf::Event &event, 
    AppState &currentState, 
    TempValues &tempValues,
    PendulumBuilder &builder, 
    Pendulum *&currentPendulum
)
{
    if(currentState != AppState::RUNNING)
    {
        if (event.is<sf::Event::MouseButtonPressed>()) 
        {
            if (currentState == AppState::SETUP_ORIGIN) 
            {
                builder.setOrigin(tempValues.mousePos);
                currentState = AppState::SETUP_BOBS; 
                std::cout << "Origin Set. Place Bob #" << (builder.getBobCount() + 1) << ".\n";
            }
            else if (currentState == AppState::SETUP_BOBS) 
            {
                tempValues.lockedPos = tempValues.mousePos;
                tempValues.currentMass = 20.0f;
                currentState = AppState::CONFIGURING_BOB;
                std::cout << "Position Locked. Adjust Mass (Arrows), then Enter to Add.\n";
            }
        }

        if (const auto* key = event.getIf<sf::Event::KeyPressed>()) 
        {
            if (currentState == AppState::CONFIGURING_BOB) 
            {
                if (key->code == sf::Keyboard::Key::Up) tempValues.currentMass += 2.0f;
                if (key->code == sf::Keyboard::Key::Down) tempValues.currentMass = std::max(2.0f, tempValues.currentMass - 2.0f);
                
                if (key->code == sf::Keyboard::Key::Enter) 
                {
                    builder.addBob(tempValues.lockedPos, tempValues.currentMass);
                    
                    std::cout << "Bob Added. Total: " << builder.getBobCount() << "\n";
                    std::cout << "Place next bob OR press Enter again to LAUNCH.\n";
                    
                    currentState = AppState::SETUP_BOBS;
                }
            }
            else if (currentState == AppState::SETUP_BOBS && key->code == sf::Keyboard::Key::Enter) 
            {
                if (builder.getBobCount() > 0) 
                {
                    currentPendulum = builder.build();
                    if (currentPendulum) 
                    {
                        currentState = AppState::RUNNING;
                        std::cout << "Simulation Started!\n";
                    }
                }
            }
        }
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode({1920, 1080}), "N-Pendulum Builder");
    window.setFramerateLimit(60);

    PendulumBuilder builder;
    Pendulum* currentPendulum = nullptr;
    
    AppState currentState = AppState::SETUP_ORIGIN;
    TempValues tempValues;
    sf::Clock clock;

    while (window.isOpen()) 
    {
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos = window.mapPixelToCoords(mousePixel);

        tempValues.mousePos = mousePos;

        while (const auto event = window.pollEvent()) 
        {
            if (event->is<sf::Event::Closed>()) window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) 
            {
                if (key->code == sf::Keyboard::Key::R)
                {
                    delete currentPendulum;
                    currentPendulum = nullptr;
                    builder.reset();
                    currentState = AppState::SETUP_ORIGIN;
                    std::cout << "Reset. Place Origin.\n";
                }
            }
            defineActionState(*event, currentState, tempValues, builder, currentPendulum);
        }

        if (currentState == AppState::RUNNING && currentPendulum) 
        {
            float dt = clock.restart().asSeconds();
            if (dt > 0.1f) dt = 0.1f;
            for(int i=0; i<10; ++i) currentPendulum->update(dt/10.0);
        } 
        else 
        {
            clock.restart();
        }

        window.clear(sf::Color::Black);

        if (currentState == AppState::RUNNING && currentPendulum) 
        {
            currentPendulum->draw(window);
        }
        else 
        {
            builder.drawPreview(window);

            if (currentState == AppState::SETUP_BOBS && builder.isReadyForBobs()) 
            {
                sf::Vertex line[] = {
                    {builder.getLastPosition(), sf::Color::Yellow},
                    {tempValues.mousePos, sf::Color::Yellow}
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
            else if (currentState == AppState::CONFIGURING_BOB) 
            {
                sf::Vertex line[] = {
                    {builder.getLastPosition(), sf::Color::White},
                    {tempValues.lockedPos, sf::Color::White}
                };
                window.draw(line, 2, sf::PrimitiveType::Lines);

                sf::CircleShape ghost(tempValues.currentMass);
                ghost.setOrigin({tempValues.currentMass, tempValues.currentMass});
                ghost.setPosition(tempValues.lockedPos);
                ghost.setFillColor(sf::Color::Red);
                window.draw(ghost);
            }
        }

        window.display();
    }
    
    delete currentPendulum;
    return 0;
}