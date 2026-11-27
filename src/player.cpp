#include "player.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include <iostream>

const float Player::RADIUS = 10.0f;

void Player::update() {
    std::cout << "Hello, world!\n";
}

void Player::draw(sf::RenderWindow &window) {
    window.draw(render_shape);
}

Player Player::create() {
    Player to_return;

    sf::ConvexShape to_return_render_shape;
    to_return_render_shape.setPointCount(3);
    to_return_render_shape.setPoint(0, sf::Vector2f(50.0f, 0.0f));
    to_return_render_shape.setPoint(1, sf::Vector2f(0.0f, 15.0f));
    to_return_render_shape.setPoint(2, sf::Vector2f(0.0f, -15.0f));

    to_return.render_shape = to_return_render_shape;
    to_return.position_x = 0.0f;
    to_return.position_y = 0.0f;
    to_return.velocity_x = 0.0f;
    to_return.velocity_y = 0.0f;

    return to_return;
}
