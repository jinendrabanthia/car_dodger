#pragma once

#include "Car.h"

class ObstacleCar : public Car {
public:
    ObstacleCar();

    void update(float dt) override;
    void reset(float topY, int lane, float speed, float gameSpeed);
    bool isOffScreen(float screenHeight) const;

    bool isActive() const;
    void setActive(bool active);

private:
    float m_speed;
    float m_gameSpeed;
    bool  m_active;
};
