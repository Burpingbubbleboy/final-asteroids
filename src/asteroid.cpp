#include "asteroid.h"
#include "SFML/System/Vector2.hpp"
#include "math_utils.h"
#include "player.h"
#include <cmath>

const float Asteroid::RADIUS = 60.0f;
const float Asteroid::TRACKER_SPEED = 40.0f;
const sf::Vector2f Asteroid::POSITION_A = sf::Vector2f(0.0f, 300.0f);
const sf::Vector2f Asteroid::POSITION_B = sf::Vector2f(800.0f, 300.0f);
const sf::Vector2f Asteroid::POSITION_C = sf::Vector2f(400.0f, 0.0f);
const sf::Vector2f Asteroid::POSITION_D = sf::Vector2f(400.0f, 600.0f);

void Asteroid::update(float deltaTime) {
    if (is_destroyed) {
        return;
    }

    if (is_tracker && !player_ref->is_dead) {
        sf::Vector2f direction = utils_get_direction(
            position_x, position_y,
            player_ref->position_x, player_ref->position_y
        );

        sf::Vector2f direction_normalized = utils_get_normalized(direction);

        velocity_x = -direction_normalized.x * TRACKER_SPEED;
        velocity_y = -direction_normalized.y * TRACKER_SPEED;

        position_x += velocity_x * deltaTime;
        position_y += velocity_y * deltaTime;

        // sync where the render shape thinks we are with where we actually are
        render_shape.setPosition(position_x, position_y);
    }

    else {
        position_x += velocity_x * deltaTime;
        position_y += velocity_y * deltaTime;

        // wrap around positions. couldn't figure out how to use the constants in main.cpp
        if (position_x > 800) { position_x = 0; }
        if (position_x < 0) { position_x = 800; }
        if (position_y > 600) { position_y = 0; }
        if (position_y < 0) { position_y = 600; }

        // sync where the render shape thinks we are with where we actually are
        render_shape.setPosition(position_x, position_y);
    }
}

void Asteroid::draw(sf::RenderWindow &window) {
    if (is_destroyed) {
        return;
    }

    window.draw(render_shape);
}

Asteroid Asteroid::create(Player &player) {
    Asteroid to_return;

    // this is the amazing cool extra feature as part of the rubric.
    if (rand() % 8 == 0) {
        to_return.is_tracker = true;
    }

    sf::ConvexShape to_return_render_shape;

    int point_count = rand() % 4 + 5; // muh, poor statistical properties...

    to_return_render_shape.setPointCount(point_count);
    to_return_render_shape.setFillColor(sf::Color::Transparent);
    to_return_render_shape.setOutlineThickness(2.0f);

    if (to_return.is_tracker) {
        to_return_render_shape.setOutlineColor(sf::Color::Green);
    }

    // this is for generating a random visual shape for the asteroid
    // the way it works is by picking points along the unit circle in a counterclockwise order
    // this doesn't make asteroids look *super* unique by itself, though.
    for (int i = 0; i < point_count; i++) {
        float circle_x = std::cos((float) i / point_count * PI * 2) * RADIUS;
        float circle_y = std::sin((float) i / point_count * PI * 2) * RADIUS;
        to_return_render_shape.setPoint(i, sf::Vector2f(circle_x, circle_y));
    }

    // rotate the asteroid to try and make asteroids look more unique
    // this seems to make each one look unique enough, I guess.
    to_return_render_shape.rotate(rand() % 360);

    to_return.render_shape = to_return_render_shape;
    to_return.player_ref = &player;

    int x_multiplier = 1;
    int y_multiplier = 1;

    if (rand() % 2 == 0) {
        x_multiplier = -1;
    }

    if (rand() % 2 == 0) {
        y_multiplier = -1;
    }

    // yes, hypothetically an asteroid could spawn that just doesn't move.
    // this is okay because then they serve as stationary obstacles rather than moving ones.
    to_return.velocity_x = (rand() % 10000) / 350.0f * x_multiplier;
    to_return.velocity_y = (rand() % 10000) / 350.0f * y_multiplier;

    // sorry, what's the syntax for std::visit() in C++?
    // also yeah. the positions don't feel very random. but, ah, well, it's GOOD ENOUGH!!
    switch (rand() % 4) {
        case 0:
            to_return.position_x = POSITION_A.x;
            to_return.position_y = POSITION_A.y;
            break;

        case 1:
            to_return.position_x = POSITION_B.x;
            to_return.position_y = POSITION_B.y;
            break;

        case 2:
            to_return.position_x = POSITION_C.x;
            to_return.position_y = POSITION_C.y;
            break;

        case 3:
            to_return.position_x = POSITION_D.x;
            to_return.position_y = POSITION_D.y;
            break;
    }

    return to_return;
}
