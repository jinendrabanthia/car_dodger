#include "ObstacleCar.h"

ObstacleCar::ObstacleCar()
    : m_speed(0.0f)
    , m_gameSpeed(1.0f)
    , m_active(false)
{
}

void ObstacleCar::update(float dt) {
    if (!m_active) return;

    // Move downward at speed * gameSpeed
    m_y += m_speed * m_gameSpeed * dt;
    syncSpritePosition();
}

void ObstacleCar::reset(float topY, int lane, float speed, float gameSpeed) {
    m_speed = speed;
    m_gameSpeed = gameSpeed;
    m_active = true;

    // Calculate X position based on lane (centered in lane)
    float laneCenter = ROAD_LEFT + (lane * LANE_WIDTH) + (LANE_WIDTH / 2.0f);
    setPosition(laneCenter, topY);
}

bool ObstacleCar::isOffScreen(float screenHeight) const {
    return m_y > screenHeight + 100.0f;
}

bool ObstacleCar::isActive() const {
    return m_active;
}

void ObstacleCar::setActive(bool active) {
    m_active = active;
}
