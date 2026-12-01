#ifndef ASTEROID_H
#define ASTEROID_H

#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/System/Vector2.hpp"
#include "player.h"

struct Asteroid {
    static const float RADIUS;
    static const float TRACKER_SPEED;
    static const sf::Vector2f POSITION_A;
    static const sf::Vector2f POSITION_B;
    static const sf::Vector2f POSITION_C;
    static const sf::Vector2f POSITION_D;

    sf::ConvexShape render_shape;
    Player *player_ref; // non owning
    float position_x = 0.0f;
    float position_y = 0.0f;
    float velocity_x = 0.0f;
    float velocity_y = 0.0f;
    bool is_tracker = false;

    // so cool story, but I couldn't figure out how to safely remove an asteroid from the
    // vector in main.cpp without causing a segfault because I don't write games much in C++ (for good reason).
    // using a flag was a bandaid workaround that I thought about using for 5 seconds before committing to it.
    bool is_destroyed = false;

    static Asteroid create(Player &player);

    void update(float deltaTime);
    void draw(sf::RenderWindow &window);
};

#endif
