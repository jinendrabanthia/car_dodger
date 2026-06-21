#include "ParticleSystem.h"
#include <algorithm>

ParticleSystem::ParticleSystem() {
    m_particles.reserve(MAX_PARTICLES);
}

void ParticleSystem::emit(float x, float y, sf::Vector2f direction,
                          sf::Color color, float speed, float size) {
    if (static_cast<int>(m_particles.size()) >= MAX_PARTICLES) return;

    Particle p;
    p.shape.setSize({size, size});
    p.shape.setFillColor(color);
    p.shape.setPosition(x, y);
    p.velocity = direction * speed;
    p.lifetime = PARTICLE_LIFETIME;
    p.maxLifetime = PARTICLE_LIFETIME;

    m_particles.push_back(std::move(p));
}

void ParticleSystem::update(float dt) {
    for (auto& p : m_particles) {
        p.lifetime -= dt;

        // Move
        p.shape.move(p.velocity * dt);

        // Fade alpha based on remaining lifetime
        float ratio = std::max(0.0f, p.lifetime / p.maxLifetime);
        sf::Color c = p.shape.getFillColor();
        c.a = static_cast<sf::Uint8>(255.0f * ratio);
        p.shape.setFillColor(c);
    }

    // Remove dead particles
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
                        [](const Particle& p) { return p.lifetime <= 0.0f; }),
        m_particles.end()
    );
}

void ParticleSystem::draw(sf::RenderWindow& window) const {
    for (const auto& p : m_particles) {
        window.draw(p.shape);
    }
}

void ParticleSystem::clear() {
    m_particles.clear();
}
