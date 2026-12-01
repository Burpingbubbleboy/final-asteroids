#include "bullet.h"
#include <iostream>

const float Bullet::RADIUS = 5.0f;
const float Bullet::SPEED = 120.0f;

void Bullet::update(float deltaTime) {
    if (is_destroyed) {
        return;
    }

    position_x += velocity_x * deltaTime * SPEED;
    position_y += velocity_y * deltaTime * SPEED;

    // "if you're outside of the playspace, mark yourself for removal"
    if (position_x > 800) { is_destroyed = true; }
    if (position_x < 0) { is_destroyed = true; }
    if (position_y > 600) { is_destroyed = true; }
    if (position_y < 0) { is_destroyed = true; }

    // sync where the render shape thinks we are with where we actually are
    render_shape.setPosition(sf::Vector2f(position_x, position_y));
}

void Bullet::draw(sf::RenderWindow &window) {
    if (is_destroyed) {
        return;
    }

    window.draw(render_shape);
}

void Bullet::reset(float pos_x, float pos_y, float vel_x, float vel_y) {
    std::cout << "I WAS RESET\n";
    is_destroyed = false;
    velocity_x = vel_x;
    velocity_y = vel_y;
    position_x = pos_x;
    position_y = pos_y;
}

Bullet Bullet::create() {
    Bullet to_return;

    sf::ConvexShape to_return_render_shape;

    to_return_render_shape.setPointCount(4);
    to_return_render_shape.setPoint(0, sf::Vector2f(-RADIUS, RADIUS));
    to_return_render_shape.setPoint(1, sf::Vector2f(-RADIUS, -RADIUS));
    to_return_render_shape.setPoint(2, sf::Vector2f(RADIUS, -RADIUS));
    to_return_render_shape.setPoint(3, sf::Vector2f(RADIUS, RADIUS));
    to_return_render_shape.setFillColor(sf::Color::Transparent);
    to_return_render_shape.setOutlineThickness(2.0f);

    to_return.render_shape = to_return_render_shape;
    to_return.position_x = 400.0f;
    to_return.position_y = 300.0f;
    to_return.velocity_x = 0.0f;
    to_return.velocity_y = 0.0f;

    return to_return;
}
