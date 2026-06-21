#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Constants.h"

struct Particle {
    sf::RectangleShape shape;
    sf::Vector2f velocity;
    float lifetime;
    float maxLifetime;
};

class ParticleSystem {
public:
    ParticleSystem();

    void emit(float x, float y, sf::Vector2f direction, sf::Color color,
              float speed = 50.0f, float size = PARTICLE_SIZE);
    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void clear();

private:
    std::vector<Particle> m_particles;
};
