#ifndef PLAYER_H
#define PLAYER_H

#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"

struct Player {
    static const float RADIUS;

    sf::ConvexShape render_shape;
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    float rotation;

    static Player create();

    void update();
    void draw(sf::RenderWindow &window);
};

#endif
