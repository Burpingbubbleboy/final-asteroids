#ifndef ASTEROID_H
#define ASTEROID_H

#include "SFML/Graphics/ConvexShape.hpp"
struct Asteroid {
    static const float RADIUS;

    sf::ConvexShape render_shape;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float radius;

    static Asteroid create();

    void update();
};

#endif
