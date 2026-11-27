#include "asteroid.h"
#include <iostream>

const float Asteroid::RADIUS = 20.0f;

void Asteroid::update() {
    std::cout << "AAAAAAAAAAAAAA\n";
}

Asteroid Asteroid::create() {
    Asteroid to_return;

    sf::ConvexShape to_return_render_shape;
    to_return_render_shape.setPointCount(3);

    to_return.render_shape = to_return_render_shape;
    to_return.position_x = 0.0f;
    to_return.position_y = 0.0f;
    to_return.velocity_x = 0.0f;
    to_return.velocity_y = 0.0f;

    return to_return;
}
