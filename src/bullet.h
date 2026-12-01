#ifndef BULLET_H
#define BULLET_H

#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

struct Bullet {
    static const float RADIUS;
    static const float SPEED;

    sf::ConvexShape render_shape;

    float position_x = 0.0f;
    float position_y = 0.0f;
    float velocity_x = 0.0f;
    float velocity_y = 0.0f;

    bool is_destroyed = true; // "is inactive" sorta.

    static Bullet create();

    void reset(float pos_x, float pos_y, float vel_x, float vel_y);
    void update(float deltaTime); // forwarded from player
    void draw(sf::RenderWindow &window); // forwarded from player. weird I know.
};

#endif
