#include "Game.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <sstream>
#include <iomanip>

Game::Game()
    : m_window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_TITLE,
               sf::Style::Titlebar | sf::Style::Close)
    , m_state(GameState::MENU)
    , m_roadScrollOffset(0.0f)
    , m_gameSpeed(INITIAL_GAME_SPEED)
    , m_spawnTimer(0.0f)
    , m_spawnInterval(BASE_SPAWN_INTERVAL)
    , m_score(0)
    , m_highScore(0)
    , m_scoreAccum(0.0f)
    , m_timePlayed(0.0f)
    , m_rng(std::random_device{}())
{
    m_window.setFramerateLimit(144);
    loadAssets();
    initUI();
    resetGame();
}

void Game::loadAssets() {
    // Load textures
    m_textures.load("player", "assets/textures/player_car.png");
    m_textures.load("enemy", "assets/textures/enemy_cars.png");
    m_textures.load("road", "assets/textures/road.png");

    // Set up player texture
    m_player.setTexture(m_textures.get("player"));

    // Scale player car to fit nicely in a lane (~50x90 pixels)
    {
        sf::FloatRect pb = m_player.getBounds();
        float targetW = 50.0f;
        float targetH = 90.0f;
        m_player.setScale(targetW / pb.width, targetH / pb.height);
    }

    // Setup road sprites for parallax scrolling
    sf::Texture& roadTex = m_textures.get("road");
    roadTex.setRepeated(true);
    m_roadSprite1.setTexture(roadTex);
    m_roadSprite2.setTexture(roadTex);

    // Scale road to fit window width, and tile vertically
    float roadTexWidth = static_cast<float>(roadTex.getSize().x);
    float roadTexHeight = static_cast<float>(roadTex.getSize().y);
    float roadScaleX = static_cast<float>(WINDOW_WIDTH) / roadTexWidth;
    float roadScaleY = static_cast<float>(WINDOW_HEIGHT) / roadTexHeight;
    float roadScale = std::max(roadScaleX, roadScaleY);

    m_roadSprite1.setScale(roadScale, roadScale);
    m_roadSprite2.setScale(roadScale, roadScale);

    float scaledHeight = roadTexHeight * roadScale;
    m_roadSprite1.setPosition(0.0f, 0.0f);
    m_roadSprite2.setPosition(0.0f, -scaledHeight);

    // Set up enemy textures and scale them to lane-appropriate size
    for (auto& enemy : m_enemyPool) {
        enemy.setTexture(m_textures.get("enemy"));
        sf::FloatRect eb = enemy.getBounds();
        float eTargetW = 55.0f;
        float eTargetH = 95.0f;
        enemy.setScale(eTargetW / eb.width, eTargetH / eb.height);
    }
}

void Game::initUI() {
    // Try to load a font - use a basic system font
    // First try common Windows font paths
    bool fontLoaded = false;
    const char* fontPaths[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/calibri.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "assets/fonts/game_font.ttf"
    };

    for (const auto* path : fontPaths) {
        if (m_font.loadFromFile(path)) {
            fontLoaded = true;
            break;
        }
    }

    if (!fontLoaded) {
        std::cerr << "WARNING: No font found. Text will not display." << std::endl;
    }

    // Title
    m_titleText.setFont(m_font);
    m_titleText.setString("ROAD RUSH");
    m_titleText.setCharacterSize(72);
    m_titleText.setFillColor(sf::Color(255, 70, 70));
    m_titleText.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = m_titleText.getLocalBounds();
    m_titleText.setOrigin(titleBounds.width / 2.0f, titleBounds.height / 2.0f);
    m_titleText.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 3.0f);

    // Menu prompt
    m_promptText.setFont(m_font);
    m_promptText.setString("Press ENTER to Start");
    m_promptText.setCharacterSize(28);
    m_promptText.setFillColor(sf::Color(220, 220, 220));
    sf::FloatRect promptBounds = m_promptText.getLocalBounds();
    m_promptText.setOrigin(promptBounds.width / 2.0f, promptBounds.height / 2.0f);
    m_promptText.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f + 40.0f);

    // Score (playing)
    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(24);
    m_scoreText.setFillColor(sf::Color::White);
    m_scoreText.setPosition(20.0f, 15.0f);

    // High score
    m_highScoreText.setFont(m_font);
    m_highScoreText.setCharacterSize(18);
    m_highScoreText.setFillColor(sf::Color(180, 180, 180));
    m_highScoreText.setPosition(20.0f, 45.0f);

    // Game over text
    m_gameOverText.setFont(m_font);
    m_gameOverText.setString("GAME OVER");
    m_gameOverText.setCharacterSize(64);
    m_gameOverText.setFillColor(sf::Color(255, 50, 50));
    m_gameOverText.setStyle(sf::Text::Bold);
    sf::FloatRect goBounds = m_gameOverText.getLocalBounds();
    m_gameOverText.setOrigin(goBounds.width / 2.0f, goBounds.height / 2.0f);
    m_gameOverText.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 3.0f);

    // Game over score
    m_gameOverScoreText.setFont(m_font);
    m_gameOverScoreText.setCharacterSize(32);
    m_gameOverScoreText.setFillColor(sf::Color::White);

    // Retry prompt
    m_retryText.setFont(m_font);
    m_retryText.setString("Press R to Retry  |  ESC for Menu");
    m_retryText.setCharacterSize(22);
    m_retryText.setFillColor(sf::Color(200, 200, 200));
    sf::FloatRect retryBounds = m_retryText.getLocalBounds();
    m_retryText.setOrigin(retryBounds.width / 2.0f, retryBounds.height / 2.0f);
    m_retryText.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f + 80.0f);
}

void Game::run() {
    sf::Clock clock;
    float accumulator = 0.0f;

    while (m_window.isOpen()) {
        float frameTime = clock.restart().asSeconds();

        // Cap frame time to prevent spiral of death
        if (frameTime > 0.1f) frameTime = 0.1f;

        processEvents();

        if (m_state == GameState::PLAYING) {
            accumulator += frameTime;

            // Fixed timestep physics updates
            while (accumulator >= FIXED_DT) {
                m_player.handleInput();
                update(FIXED_DT);
                accumulator -= FIXED_DT;
            }
        }

        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        }

        if (event.type == sf::Event::KeyPressed) {
            switch (m_state) {
                case GameState::MENU:
                    if (event.key.code == sf::Keyboard::Return) {
                        resetGame();
                        m_state = GameState::PLAYING;
                    }
                    if (event.key.code == sf::Keyboard::Escape) {
                        m_window.close();
                    }
                    break;

                case GameState::PLAYING:
                    if (event.key.code == sf::Keyboard::Escape) {
                        m_state = GameState::MENU;
                    }
                    break;

                case GameState::GAME_OVER:
                    if (event.key.code == sf::Keyboard::R) {
                        resetGame();
                        m_state = GameState::PLAYING;
                    }
                    if (event.key.code == sf::Keyboard::Escape) {
                        m_state = GameState::MENU;
                    }
                    break;
            }
        }
    }
}

void Game::update(float dt) {
    // Update player
    m_player.update(dt);

    // Update road scrolling
    updateRoadScroll(dt);

    // Update difficulty
    updateDifficulty(dt);

    // Spawn timer
    m_spawnTimer += dt;
    if (m_spawnTimer >= m_spawnInterval) {
        spawnEnemy();
        m_spawnTimer = 0.0f;
    }

    // Update enemies
    for (auto& enemy : m_enemyPool) {
        if (enemy.isActive()) {
            enemy.update(dt);

            // Recycle if off-screen
            if (enemy.isOffScreen(static_cast<float>(WINDOW_HEIGHT))) {
                enemy.setActive(false);
            }
        }
    }

    // Check collisions
    checkCollisions();

    // Update particles
    emitParticles();
    m_particles.update(dt);

    // Update score
    m_scoreAccum += m_gameSpeed * dt * 10.0f;
    m_score = static_cast<int>(m_scoreAccum);

    m_timePlayed += dt;
}

void Game::render() {
    m_window.clear(sf::Color(30, 30, 30));

    switch (m_state) {
        case GameState::MENU:
            renderMenu();
            break;
        case GameState::PLAYING:
            renderPlaying();
            break;
        case GameState::GAME_OVER:
            renderGameOver();
            break;
    }

    m_window.display();
}

void Game::spawnEnemy() {
    // Find first inactive enemy in pool
    for (auto& enemy : m_enemyPool) {
        if (!enemy.isActive()) {
            // Random lane
            std::uniform_int_distribution<int> laneDist(0, NUM_LANES - 1);
            int lane = laneDist(m_rng);

            // Random speed with variance
            std::uniform_real_distribution<float> speedDist(
                ENEMY_BASE_SPEED * m_gameSpeed - ENEMY_SPEED_VARIANCE,
                ENEMY_BASE_SPEED * m_gameSpeed + ENEMY_SPEED_VARIANCE
            );
            float speed = speedDist(m_rng);

            // Spawn above screen
            enemy.reset(-120.0f, lane, speed, 1.0f);
            return;
        }
    }
    // All enemies in use - skip this spawn
}

void Game::checkCollisions() {
    sf::FloatRect playerHitbox = m_player.getHitbox();

    for (auto& enemy : m_enemyPool) {
        if (enemy.isActive()) {
            if (playerHitbox.intersects(enemy.getHitbox())) {
                // Game over!
                if (m_score > m_highScore) {
                    m_highScore = m_score;
                }
                m_state = GameState::GAME_OVER;
                return;
            }
        }
    }
}

void Game::updateDifficulty(float dt) {
    // Increase game speed over time
    m_gameSpeed += GAME_SPEED_INCREMENT * dt;
    if (m_gameSpeed > MAX_GAME_SPEED) {
        m_gameSpeed = MAX_GAME_SPEED;
    }

    // Decrease spawn interval as game speeds up
    m_spawnInterval = BASE_SPAWN_INTERVAL / m_gameSpeed;
    if (m_spawnInterval < MIN_SPAWN_INTERVAL) {
        m_spawnInterval = MIN_SPAWN_INTERVAL;
    }
}

void Game::updateRoadScroll(float dt) {
    float scrollSpeed = 300.0f * m_gameSpeed;
    m_roadScrollOffset += scrollSpeed * dt;

    // Get the scaled height of the road texture
    float texHeight = static_cast<float>(m_textures.get("road").getSize().y);
    float scaledHeight = texHeight * m_roadSprite1.getScale().y;

    // Wrap around
    if (m_roadScrollOffset >= scaledHeight) {
        m_roadScrollOffset -= scaledHeight;
    }

    m_roadSprite1.setPosition(0.0f, m_roadScrollOffset);
    m_roadSprite2.setPosition(0.0f, m_roadScrollOffset - scaledHeight);
}

void Game::emitParticles() {
    // Exhaust particles (always when moving)
    sf::Vector2f exhaust = m_player.getExhaustPos();
    std::uniform_real_distribution<float> jitter(-10.0f, 10.0f);

    // Small gray exhaust puffs
    m_particles.emit(
        exhaust.x + jitter(m_rng), exhaust.y,
        {jitter(m_rng) * 0.1f, 1.0f},
        sf::Color(150, 150, 150, 200),
        30.0f * m_gameSpeed, 2.0f
    );

    // Tire marks when turning sharply
    if (m_player.isTurningSharply()) {
        sf::Vector2f leftTire = m_player.getLeftTirePos();
        sf::Vector2f rightTire = m_player.getRightTirePos();

        sf::Color tireColor(40, 40, 40, 220);

        m_particles.emit(leftTire.x, leftTire.y, {0.0f, 1.0f}, tireColor, 20.0f, 4.0f);
        m_particles.emit(rightTire.x, rightTire.y, {0.0f, 1.0f}, tireColor, 20.0f, 4.0f);
    }
}

void Game::resetGame() {
    m_gameSpeed = INITIAL_GAME_SPEED;
    m_spawnTimer = 0.0f;
    m_spawnInterval = BASE_SPAWN_INTERVAL;
    m_score = 0;
    m_scoreAccum = 0.0f;
    m_timePlayed = 0.0f;

    m_player.reset();
    m_particles.clear();

    for (auto& enemy : m_enemyPool) {
        enemy.setActive(false);
    }
}

void Game::renderMenu() {
    // Draw scrolling road as background
    m_window.draw(m_roadSprite1);
    m_window.draw(m_roadSprite2);

    // Semi-transparent overlay
    sf::RectangleShape overlay({static_cast<float>(WINDOW_WIDTH),
                                 static_cast<float>(WINDOW_HEIGHT)});
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    m_window.draw(overlay);

    // Title with pulsing effect
    float pulse = 1.0f + 0.05f * std::sin(m_timePlayed * 3.0f);
    m_titleText.setScale(pulse, pulse);
    m_window.draw(m_titleText);

    // Prompt
    // Blink effect
    float alpha = 128.0f + 127.0f * std::sin(m_timePlayed * 4.0f);
    m_promptText.setFillColor(sf::Color(220, 220, 220, static_cast<sf::Uint8>(alpha)));
    m_window.draw(m_promptText);

    // Slowly scroll road in menu too
    m_roadScrollOffset += 0.5f;
    float texHeight = static_cast<float>(m_textures.get("road").getSize().y);
    float scaledHeight = texHeight * m_roadSprite1.getScale().y;
    if (m_roadScrollOffset >= scaledHeight) m_roadScrollOffset -= scaledHeight;
    m_roadSprite1.setPosition(0.0f, m_roadScrollOffset);
    m_roadSprite2.setPosition(0.0f, m_roadScrollOffset - scaledHeight);

    // Increment time for animations
    m_timePlayed += 1.0f / 60.0f;
}

void Game::renderPlaying() {
    // Road
    m_window.draw(m_roadSprite1);
    m_window.draw(m_roadSprite2);

    // Particles (behind cars)
    m_particles.draw(m_window);

    // Enemies
    for (const auto& enemy : m_enemyPool) {
        if (enemy.isActive()) {
            enemy.draw(m_window);
        }
    }

    // Player
    m_player.draw(m_window);

    // HUD
    std::ostringstream ss;
    ss << "Score: " << m_score;
    m_scoreText.setString(ss.str());
    m_window.draw(m_scoreText);

    std::ostringstream hs;
    hs << "Best: " << m_highScore;
    m_highScoreText.setString(hs.str());
    m_window.draw(m_highScoreText);

    // Speed indicator
    sf::Text speedText;
    speedText.setFont(m_font);
    std::ostringstream spd;
    spd << std::fixed << std::setprecision(1) << "Speed: " << m_gameSpeed << "x";
    speedText.setString(spd.str());
    speedText.setCharacterSize(18);
    speedText.setFillColor(sf::Color(255, 200, 50));
    speedText.setPosition(WINDOW_WIDTH - 140.0f, 15.0f);
    m_window.draw(speedText);
}

void Game::renderGameOver() {
    // Keep the last frame visible
    m_window.draw(m_roadSprite1);
    m_window.draw(m_roadSprite2);
    m_particles.draw(m_window);
    for (const auto& enemy : m_enemyPool) {
        if (enemy.isActive()) enemy.draw(m_window);
    }
    m_player.draw(m_window);

    // Dark overlay
    sf::RectangleShape overlay({static_cast<float>(WINDOW_WIDTH),
                                 static_cast<float>(WINDOW_HEIGHT)});
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    m_window.draw(overlay);

    // Game over text
    m_window.draw(m_gameOverText);

    // Score
    std::ostringstream ss;
    ss << "Score: " << m_score;
    if (m_score >= m_highScore) {
        ss << "  (NEW BEST!)";
        m_gameOverScoreText.setFillColor(sf::Color(255, 215, 0));
    } else {
        m_gameOverScoreText.setFillColor(sf::Color::White);
    }
    m_gameOverScoreText.setString(ss.str());
    sf::FloatRect scoreBounds = m_gameOverScoreText.getLocalBounds();
    m_gameOverScoreText.setOrigin(scoreBounds.width / 2.0f, scoreBounds.height / 2.0f);
    m_gameOverScoreText.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f + 20.0f);
    m_window.draw(m_gameOverScoreText);

    // Retry prompt
    m_window.draw(m_retryText);
}
