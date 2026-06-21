#pragma once

// Window
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 900;
constexpr const char* WINDOW_TITLE = "ROAD RUSH";

// Physics
constexpr float FIXED_DT = 1.0f / 120.0f;  // 120 Hz physics

// Road geometry
constexpr float ROAD_LEFT = 150.0f;
constexpr float ROAD_RIGHT = 650.0f;
constexpr float ROAD_WIDTH = ROAD_RIGHT - ROAD_LEFT;
constexpr int   NUM_LANES = 4;
constexpr float LANE_WIDTH = ROAD_WIDTH / NUM_LANES;

// Player
constexpr float PLAYER_ACCEL     = 800.0f;
constexpr float PLAYER_MAX_SPEED_X = 400.0f;
constexpr float PLAYER_MAX_SPEED_Y = 300.0f;
constexpr float PLAYER_FRICTION  = 600.0f;
constexpr float PLAYER_START_Y_RATIO = 0.75f; // player starts at 75% screen height

// Enemy pool
constexpr int   POOL_SIZE = 20;
constexpr float ENEMY_BASE_SPEED = 200.0f;
constexpr float ENEMY_SPEED_VARIANCE = 100.0f;

// Difficulty
constexpr float INITIAL_GAME_SPEED     = 1.0f;
constexpr float GAME_SPEED_INCREMENT   = 0.02f;  // per second
constexpr float MAX_GAME_SPEED         = 3.5f;
constexpr float BASE_SPAWN_INTERVAL    = 1.2f;   // seconds
constexpr float MIN_SPAWN_INTERVAL     = 0.25f;

// Hitbox shrinking factor (10% on each side)
constexpr float HITBOX_SHRINK = 0.10f;

// Particle
constexpr int   MAX_PARTICLES = 500;
constexpr float PARTICLE_LIFETIME = 0.5f;
constexpr float PARTICLE_SIZE = 3.0f;
constexpr float TURN_THRESHOLD = 100.0f; // lateral velocity to trigger tire marks

// Game states
enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER
};
