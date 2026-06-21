#pragma once

#include "Car.h"
#include <SFML/Window/Keyboard.hpp>

class PlayerCar : public Car {
public:
    PlayerCar();

    void handleInput();
    void update(float dt) override;
    void reset();
    bool isTurningSharply() const;

private:
    sf::Vector2f m_acceleration;

    void applyFriction(float dt);
    void clampVelocity();
    void clampToBounds();
};
