#include "player.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Event.hpp"
#include "bullet.h"
#include "math_utils.h"
#include <cmath>
#include <iostream>

const float Player::RADIUS = 25.0f;
const float Player::MAX_VELOCITY = 150.0f;
const float Player::ACCELERATION = 50.0f;
const float Player::ROTATION_SPEED = 50000.0f;

void Player::update(float deltaTime) {
    if (is_dead) {
        return;
    }

    for (int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].update(deltaTime);
    }

    // "does as it says it does"
    // rotation for movement is read from the rotation of the render_shape
    render_shape.rotate(deltaTime * ROTATION_SPEED * (rotation_direction / 180.0f));

    float rotation_radians = render_shape.getRotation() * (PI / 180.0f);

    velocity_x += std::cos(rotation_radians) * input_direction * ACCELERATION * deltaTime;
    velocity_y += std::sin(rotation_radians) * input_direction * ACCELERATION * deltaTime;

    // the poor man's clamp.
    velocity_x = std::min(std::max(velocity_x, -MAX_VELOCITY), MAX_VELOCITY);
    velocity_y = std::min(std::max(velocity_y, -MAX_VELOCITY), MAX_VELOCITY);

    // update position based on velocity.
    // no, deltaTime isn't needed here because it was already factored in during velocity calculations.
    position_x += velocity_x * deltaTime;
    position_y += velocity_y * deltaTime;

    // wrap around positions. couldn't figure out how to use the constants in main.cpp
    if (position_x > 800) { position_x = 0; }
    if (position_x < 0) { position_x = 800; }
    if (position_y > 600) { position_y = 0; }
    if (position_y < 0) { position_y = 600; }

    // sync where the render shape thinks we are with where we actually are
    render_shape.setPosition(sf::Vector2f(position_x, position_y));
}

void Player::update_input(sf::Event &event) {
    if (is_dead) {
        return;
    }

    if (event.type == sf::Event::KeyPressed) {

        if (event.key.code == sf::Keyboard::W) {
            input_direction = 1;
        }

        if (event.key.code == sf::Keyboard::S) {
            input_direction = -1;
        }

        if (event.key.code == sf::Keyboard::A) {
            rotation_direction = -1;
        }

        if (event.key.code == sf::Keyboard::D) {
            rotation_direction = 1;
        }

        if (event.key.code == sf::Keyboard::Space && !just_fired_bullet) {

            float rotation_radians = render_shape.getRotation() * (PI / 180.0f);
            float initial_velocity_x = std::cos(rotation_radians);
            float initial_velocity_y = std::sin(rotation_radians);

            Bullet& found_bullet = find_available_bullet();

            // "argh! outta bullets I can show on screen!"
            if (&found_bullet == &NO_BULLETS) {
                return;
            }

            sound_player.play();

            found_bullet.reset(position_x, position_y, initial_velocity_x, initial_velocity_y);

            just_fired_bullet = true;
        }
    }

    // okay so normally just setting it to zero would be very naive and buggy.
    // however, we're okay if the numbers jump around a bit, because the
    // player movement is supposed to be very slidy and "non instant" in asteroids.
    else if (event.type == sf::Event::KeyReleased) {

        if (event.key.code == sf::Keyboard::W) {
            input_direction = 0;
        }

        if (event.key.code == sf::Keyboard::S) {
            input_direction = 0;
        }

        if (event.key.code == sf::Keyboard::A) {
            rotation_direction = 0;
        }

        if (event.key.code == sf::Keyboard::D) {
            rotation_direction = 0;
        }

        if (event.key.code == sf::Keyboard::Space) {
            just_fired_bullet = false;
        }
    }
}

void Player::draw(sf::RenderWindow &window) {
    if (is_dead) {
        return;
    }

    for (int i = 0; i < BULLET_COUNT; i++) {
        bullets[i].draw(window);
    }

    window.draw(render_shape);
}

Bullet& Player::find_available_bullet() {
    for (int i = 0; i < BULLET_COUNT; i++) {
        if (bullets[i].is_destroyed) {
            return bullets[i];
        }
    }

    return NO_BULLETS;
}

Player Player::create() {
    Player to_return;

    for (int i = 0; i < BULLET_COUNT; i++) {
        to_return.bullets[i] = Bullet::create();
    }

    if (!to_return.shoot_sound.loadFromFile("sounds/shoot.ogg")) {
        std::cerr << "Fatal error! Could not load player death sound!\n";
        exit(-1);
    }
    to_return.sound_player.setBuffer(to_return.shoot_sound);

    sf::ConvexShape to_return_render_shape;
    to_return_render_shape.setPointCount(3);
    to_return_render_shape.setPoint(0, sf::Vector2f(30.0f, 0.0f));
    to_return_render_shape.setPoint(1, sf::Vector2f(0.0f, 10.0f));
    to_return_render_shape.setPoint(2, sf::Vector2f(0.0f, -10.0f));
    to_return_render_shape.setFillColor(sf::Color::Transparent);
    to_return_render_shape.setOutlineThickness(2.0f);

    to_return.render_shape = to_return_render_shape;
    to_return.position_x = 400.0f;
    to_return.position_y = 300.0f;
    to_return.velocity_x = 0.0f;
    to_return.velocity_y = 0.0f;

    return to_return;
}
