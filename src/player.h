#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Audio.hpp>
#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "bullet.h"
#include <vector>

struct Player {
    static const float RADIUS;
    static const float MAX_VELOCITY;
    static const float ACCELERATION;
    static const float ROTATION_SPEED;
    static const int BULLET_COUNT = 5;

    sf::ConvexShape render_shape;
    sf::SoundBuffer shoot_sound;
    sf::Sound sound_player;

    // uses an int because the player can only move forward or backward, not including sliding.
    // 1 = moving forwards. || -1 = moving backwards. || 0 = not moving.
    int input_direction = 0;

    // uses an int because the player can only rotate left or right.
    // 1 = rotating right. || -1 = rotating left. || 0 = not rotating.
    int rotation_direction = 0;

    float position_x = 0.0f;
    float position_y = 0.0f;
    float velocity_x = 0.0f;
    float velocity_y = 0.0f;
    float rotation = 0.0f;
    bool is_dead = false;
    bool just_fired_bullet = false;
    Bullet NO_BULLETS;

    // "so, why'd you use a C-style array instead of std::vector?"
    // well, I just wanted to naturally limit the number of bullets the player can have
    // on screen at any given moment.
    Bullet bullets[BULLET_COUNT];

    static Player create();

    Bullet& find_available_bullet();
    void update(float deltaTime);
    void update_input(sf::Event &event);
    void draw(sf::RenderWindow &window);
};

#endif
