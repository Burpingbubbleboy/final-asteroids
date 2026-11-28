#ifndef ASTEROID_H
#define ASTEROID_H

#include "SFML/Graphics/ConvexShape.hpp"

struct Asteroid {
    static const float RADIUS;

    sf::ConvexShape render_shape;
    float position_x = 0.0f;
    float position_y = 0.0f;
    float velocity_x = 0.0f;
    float velocity_y = 0.0f;

    static Asteroid create();

    void update();
};

#endif
