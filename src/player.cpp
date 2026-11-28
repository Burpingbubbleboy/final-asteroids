#include "player.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Event.hpp"
#include "math_utils.h"
#include <cmath>

const float Player::RADIUS = 25.0f;
const float Player::MAX_VELOCITY = 1.0f;
const float Player::ACCELERATION = 0.1f;
const float Player::ROTATION_SPEED = 50000.0f;

void Player::update(float deltaTime) {
    if (is_dead) {
        return;
    }

    // "does as it says it does"
    // rotation for movement is read from the rotation of the render_shape
    render_shape.rotate(deltaTime * ROTATION_SPEED * (rotation_direction / 180.0f));

    float rotation_radians = render_shape.getRotation() * (PI / 180.0f);

    velocity_x += std::cos(rotation_radians) * ACCELERATION * input_direction * deltaTime;
    velocity_y += std::sin(rotation_radians) * ACCELERATION * input_direction * deltaTime;

    // the poor man's clamp.
    velocity_x = std::min(std::max(velocity_x, -MAX_VELOCITY), MAX_VELOCITY);
    velocity_y = std::min(std::max(velocity_y, -MAX_VELOCITY), MAX_VELOCITY);

    // update position based on velocity.
    // no, deltaTime isn't needed here because it was already factored in during velocity calculations.
    position_x += velocity_x;
    position_y += velocity_y;

    // wrap around positions. couldn't figure out how to use the constants in main.cpp
    if (position_x > 800) { position_x = 0; }
    if (position_x < 0) { position_x = 800; }
    if (position_y > 600) { position_y = 0; }
    if (position_y < 0) { position_y = 600; }

    // sync where the render shape thinks we are with where we actually are
    render_shape.setPosition(sf::Vector2f(position_x, position_y));
}

void Player::update_input(sf::Event &event) {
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
    }
}

void Player::draw(sf::RenderWindow &window) {
    if (is_dead) {
        return;
    }

    window.draw(render_shape);
}

Player Player::create() {
    Player to_return;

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
