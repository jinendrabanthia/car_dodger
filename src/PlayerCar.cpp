#include "PlayerCar.h"
#include <cmath>
#include <algorithm>

PlayerCar::PlayerCar()
    : m_acceleration(0.0f, 0.0f)
{
}

void PlayerCar::handleInput() {
    m_acceleration = {0.0f, 0.0f};

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        m_acceleration.x = -PLAYER_ACCEL;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        m_acceleration.x = PLAYER_ACCEL;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        m_acceleration.y = -PLAYER_ACCEL;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        m_acceleration.y = PLAYER_ACCEL;
    }
}

void PlayerCar::update(float dt) {
    // Kinematic equations:
    // v_f = v_i + a * dt
    // p_f = p_i + v_i * dt + 0.5 * a * dt^2

    // Update position using kinematic equation
    m_x += m_velocity.x * dt + 0.5f * m_acceleration.x * dt * dt;
    m_y += m_velocity.y * dt + 0.5f * m_acceleration.y * dt * dt;

    // Update velocity
    m_velocity.x += m_acceleration.x * dt;
    m_velocity.y += m_acceleration.y * dt;

    // Apply friction when no input on an axis
    applyFriction(dt);

    // Clamp velocity to max speed
    clampVelocity();

    // Clamp position to road boundaries
    clampToBounds();

    // Sync sprite
    syncSpritePosition();
}

void PlayerCar::reset() {
    m_velocity = {0.0f, 0.0f};
    m_acceleration = {0.0f, 0.0f};
    float centerX = (ROAD_LEFT + ROAD_RIGHT) / 2.0f;
    float startY = WINDOW_HEIGHT * PLAYER_START_Y_RATIO;
    setPosition(centerX, startY);
}

bool PlayerCar::isTurningSharply() const {
    return std::abs(m_velocity.x) > TURN_THRESHOLD;
}


void PlayerCar::applyFriction(float dt) {
    // X-axis friction (only when no horizontal input)
    if (m_acceleration.x == 0.0f) {
        if (m_velocity.x > 0.0f) {
            m_velocity.x -= PLAYER_FRICTION * dt;
            if (m_velocity.x < 0.0f) m_velocity.x = 0.0f;
        } else if (m_velocity.x < 0.0f) {
            m_velocity.x += PLAYER_FRICTION * dt;
            if (m_velocity.x > 0.0f) m_velocity.x = 0.0f;
        }
    }

    // Y-axis friction (only when no vertical input)
    if (m_acceleration.y == 0.0f) {
        if (m_velocity.y > 0.0f) {
            m_velocity.y -= PLAYER_FRICTION * dt;
            if (m_velocity.y < 0.0f) m_velocity.y = 0.0f;
        } else if (m_velocity.y < 0.0f) {
            m_velocity.y += PLAYER_FRICTION * dt;
            if (m_velocity.y > 0.0f) m_velocity.y = 0.0f;
        }
    }
}

void PlayerCar::clampVelocity() {
    m_velocity.x = std::clamp(m_velocity.x, -PLAYER_MAX_SPEED_X, PLAYER_MAX_SPEED_X);
    m_velocity.y = std::clamp(m_velocity.y, -PLAYER_MAX_SPEED_Y, PLAYER_MAX_SPEED_Y);
}

void PlayerCar::clampToBounds() {
    sf::FloatRect bounds = getBounds();
    float halfW = bounds.width / 2.0f;
    float halfH = bounds.height / 2.0f;

    // Horizontal clamping to road
    if (m_x - halfW < ROAD_LEFT) {
        m_x = ROAD_LEFT + halfW;
        m_velocity.x = 0.0f;
    }
    if (m_x + halfW > ROAD_RIGHT) {
        m_x = ROAD_RIGHT - halfW;
        m_velocity.x = 0.0f;
    }

    // Vertical clamping (bottom 60% of screen)
    float topLimit = WINDOW_HEIGHT * 0.4f;
    if (m_y - halfH < topLimit) {
        m_y = topLimit + halfH;
        m_velocity.y = 0.0f;
    }
    if (m_y + halfH > WINDOW_HEIGHT - 10.0f) {
        m_y = WINDOW_HEIGHT - 10.0f - halfH;
        m_velocity.y = 0.0f;
    }
}
