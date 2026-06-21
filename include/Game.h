#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include "Constants.h"
#include "TextureManager.h"
#include "PlayerCar.h"
#include "ObstacleCar.h"
#include "ParticleSystem.h"

class Game {
public:
    Game();
    void run();

private:
    // Core
    sf::RenderWindow m_window;
    TextureManager   m_textures;
    GameState        m_state;

    // Game objects
    PlayerCar m_player;
    std::array<ObstacleCar, POOL_SIZE> m_enemyPool;
    ParticleSystem m_particles;

    // Road scrolling
    sf::Sprite m_roadSprite1;
    sf::Sprite m_roadSprite2;
    float      m_roadScrollOffset;

    // Gameplay
    float m_gameSpeed;
    float m_spawnTimer;
    float m_spawnInterval;
    int   m_score;
    int   m_highScore;
    float m_scoreAccum;    // fractional score accumulator
    float m_timePlayed;

    // RNG
    std::mt19937 m_rng;

    // UI
    sf::Font m_font;
    sf::Text m_titleText;
    sf::Text m_promptText;
    sf::Text m_scoreText;
    sf::Text m_highScoreText;
    sf::Text m_gameOverText;
    sf::Text m_gameOverScoreText;
    sf::Text m_retryText;

    // Methods
    void loadAssets();
    void initUI();
    void processEvents();
    void update(float dt);
    void render();

    // Gameplay helpers
    void spawnEnemy();
    void checkCollisions();
    void updateDifficulty(float dt);
    void updateRoadScroll(float dt);
    void emitParticles();
    void resetGame();

    // Rendering helpers
    void renderMenu();
    void renderPlaying();
    void renderGameOver();
};
