#pragma once

#include "GameObject.h"

class Car : public GameObject {
public:
    Car();
    virtual ~Car() = default;

    sf::Vector2f getVelocity() const;

    // Tire positions for particle emission (world coords)
    sf::Vector2f getLeftTirePos() const;
    sf::Vector2f getRightTirePos() const;
    sf::Vector2f getExhaustPos() const;

protected:
    sf::Vector2f m_velocity;
};
