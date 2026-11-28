#ifndef ASTEROID_H
#define ASTEROID_H

#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/System/Vector2.hpp"

struct Asteroid {
    static const float RADIUS;
    static const sf::Vector2f POSITION_A;
    static const sf::Vector2f POSITION_B;
    static const sf::Vector2f POSITION_C;
    static const sf::Vector2f POSITION_D;

    sf::ConvexShape render_shape;
    float position_x = 0.0f;
    float position_y = 0.0f;
    float velocity_x = 0.0f;
    float velocity_y = 0.0f;

    static Asteroid create();

    void update(float deltaTime);
    void draw(sf::RenderWindow &window);
};

#endif
