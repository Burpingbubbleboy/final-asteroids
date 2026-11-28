#include "player.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Window/Event.hpp"
#include "math_utils.h"
#include <cmath>
#include <iostream>

const float Player::RADIUS = 10.0f;
const float Player::MAX_VELOCITY = 1.0f;
const float Player::ACCELERATION = 0.0000000001f; // I dunno, I'm not using deltaTime :/

void Player::update() {
    // "does as it says it does"
    // rotation for movement is read from the rotation of the render_shape
    render_shape.rotate(rotation_direction / 180.0f);

    float rotation_radians = render_shape.getRotation() * (PI / 180.0f);

    velocity_x += std::cos(rotation_radians) * input_direction;
    velocity_y += std::sin(rotation_radians) * input_direction;

    // the poor man's clamp.
    velocity_x = std::min(std::max(velocity_x, -MAX_VELOCITY), MAX_VELOCITY);
    velocity_y = std::min(std::max(velocity_y, -MAX_VELOCITY), MAX_VELOCITY);

    std::cout << velocity_x << "\n";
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
    window.draw(render_shape);
}

Player Player::create() {
    Player to_return;

    sf::ConvexShape to_return_render_shape;
    to_return_render_shape.setPointCount(3);
    to_return_render_shape.setPoint(0, sf::Vector2f(30.0f, 0.0f));
    to_return_render_shape.setPoint(1, sf::Vector2f(0.0f, 10.0f));
    to_return_render_shape.setPoint(2, sf::Vector2f(0.0f, -10.0f));

    to_return.render_shape = to_return_render_shape;
    to_return.position_x = 0.0f;
    to_return.position_y = 0.0f;
    to_return.velocity_x = 0.0f;
    to_return.velocity_y = 0.0f;

    return to_return;
}
