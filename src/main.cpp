#include "SFML/System/Time.hpp"
#include "asteroid.h"
#include "player.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

// notes for self:
// -----------------
// use `make linux` to buld for linux. run it as you already know how to.
// note that the linux build depends on everything inside lib-linux.
//
// use `make windows` to build for windows. run it with wine and it should work.
// note that the windows build depends on everything in the build folder except the linux stuff mentioned.
//
//
// notes for grader/professor:
// -----------------------------
// I did not use Visual Studio nor did I use SFPhysics nor SFML_VS2019.
// however, I did make sure to match the SFML version for SFML_VS2019 nuget package that we've been using (2.5.1).
// I use linux on my home computer, and I have no idea how to use C++ package managers outside of Visual Studio.
//
// controls
// ----------
// W = move forward
// S = move backward
// A = turn left
// D = turn right
// SPACE = shoot
//
//
// ai use disclosure
// --------------------------
// ai was used to:
// - help me make the Makefile
// - help me make the compile_commands.json (generated with the `bear` tool)
// - figure out where to put .dll and .so files (and where to even find them)
// - remind me of how .cpp and .h files interact so this project could be multi-file
// - figure out how to declare a static const float for a struct (who decided it couldn't be done in header files without constexpr?)


static const int WINDOW_WIDTH = 800;
static const int WINDOW_HEIGHT = 600;
static const int ASTEROID_COUNT = 4;

int main()
{
    // setup window
    sf::RenderWindow window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Asteroids"
    );

    // generate a random seed
    std::srand(std::time(nullptr));

    // big beefy gaming PCs are able to run the game at like 10k frames per second
    // naturally, deltaTime stops being measurable
    window.setFramerateLimit(999);

    // setup gameplay objects
    Player player = Player::create();

    std::vector<Asteroid> asteroids;
    for (int i = 0; i < ASTEROID_COUNT; i++) {
        asteroids.push_back(Asteroid::create());
    }

    sf::Clock deltaClock = sf::Clock();

	// I don't know what's going on with the spacing in this loop, but my IDE is making the cursor jump
	// wayyyy to the left while writing code inside here. why?
    while (window.isOpen()) {
        sf::Event event;

        /*
         * ==========================================================================================================
         * hot loop input handling
         * ==========================================================================================================
         */
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            player.update_input(event);
        }

        /*
         * ==========================================================================================================
         * hot loop updating
         * ==========================================================================================================
         */

        float deltaTime = deltaClock.restart().asSeconds();

        for (int i = 0; i < ASTEROID_COUNT; i++) {
            asteroids[i].update(deltaTime);
        }

        player.update(deltaTime);

        /*
         * ==========================================================================================================
         * hot loop drawing
         * ==========================================================================================================
         */

        window.clear(sf::Color::Black);

        for (int i = 0; i < ASTEROID_COUNT; i++) {
            asteroids[i].draw(window);
        }

        player.draw(window);

        /*
         * ==========================================================================================================
         * hot loop collision detection
         * ==========================================================================================================
         */

        for (int i = 0; i < ASTEROID_COUNT; i++) {
            sf::Vector2f difference = sf::Vector2f(
                player.position_x - asteroids[i].position_x,
                player.position_y - asteroids[i].position_y
            );

            // so, unfortunately SFML 2.5.1 doesn't have a built in way to take the square root of a vector?????
            float difference_mag = std::sqrt(difference.x * difference.x + difference.y * difference.y);
            float max_distance = player.RADIUS + asteroids[i].RADIUS;

            // if the player's radius is intersecting the asteroid's radius
            if (difference_mag <= max_distance) {
                player.is_dead = true;
            }
        }

        window.display();
    }

    return 0;
}
