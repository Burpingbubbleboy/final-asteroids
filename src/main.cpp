#include "SFML/Audio/Sound.hpp"
#include "SFML/System/Time.hpp"
#include "asteroid.h"
#include "player.h"
#include "math_utils.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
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
// notes for grader or professor:
// --------------------------------
// this entire project was written on Linux.
// ...which means I did not have access to Visual Studio nor the built-in Nuget package manager.
// ...which means I did not use SFPhysics nor SFML_VS2019.
// however! I did make sure to match the SFML version (2.5.1) that SFML_VS2019 downloads and sets up for you.
// (December 1st, 2026) the professor has given me permission to use this setup.
//
// the project makefile is able to generate builds of the game for both linux and windows,
// and I have tested that the game works on both.
//
// also, I used some C++ features and practices that we didn't cover in the lectures nor labs
// stuff like managing a multifile project + header files,
// setting a random number seed with time, some basic 2D vector and unit circle math,
// and using structs instead of classes.
// here be dragons! (also the C++ version we're using was never specified so I tried sticking to ~C++11 - C++03)
//
// not every line of code is documented, as there's a lot of things that are self explanatory
// I wrote comments almost as I actually would on a "real project" outside of school, though more numerous.
//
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
//
// every .cpp and .h file was written by hand, by me!


static const int WINDOW_WIDTH = 800;
static const int WINDOW_HEIGHT = 600;
static const int ASTEROID_COUNT = 5;

// returns true on success, false otherwise

int main()
{
    /*
     * ==========================================================================================================
     * window creation and general initialization
     * ==========================================================================================================
     */

    // setup window
    sf::RenderWindow window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Asteroids"
    );

    // srand() stands for "seed rand? I guess?"
    std::srand(std::time(nullptr));

    // load sounds zzzzzz
    sf::SoundBuffer player_death;
    sf::SoundBuffer asteroid_death;
    sf::Sound sound_player;

    if (!player_death.loadFromFile("sounds/death.ogg")) {
        std::cerr << "Fatal error! Could not load player death sound!\n";
        return -1;
    }

    if (!asteroid_death.loadFromFile("sounds/asteroid_death.ogg")) {
        std::cerr << "Fatal error! Could not load asteroid death sound!\n";
        return -1;
    }

    // big beefy gaming PCs are able to run the game at like 10k frames per second
    // naturally, deltaTime stops being measurable as a result.
    window.setFramerateLimit(999);

    // setup gameplay objects
    Player player = Player::create();

    std::vector<Asteroid> asteroids;
    for (int i = 0; i < ASTEROID_COUNT; i++) {
        asteroids.push_back(Asteroid::create(player));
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

        // check player vs asteroid collision
        for (int i = 0; i < ASTEROID_COUNT; i++) {
            if (asteroids[i].is_destroyed) { // ignore collision with dead asteroids
                continue;
            }

            sf::Vector2f difference = sf::Vector2f(
                player.position_x - asteroids[i].position_x,
                player.position_y - asteroids[i].position_y
            );

            // so, unfortunately SFML 2.5.1 doesn't have a built in way to take the magnitude/length of a vector?????
            float difference_mag = utils_get_length(difference);
            float max_distance = Player::RADIUS + Asteroid::RADIUS;

            // "if the player's radius is intersecting the asteroid's radius"
            if (difference_mag <= max_distance) {
                player.is_dead = true;
                sound_player.setBuffer(player_death);
                sound_player.play();
            }
        }

        // check bullet vs asteroid collision
        for (int i = 0; i < ASTEROID_COUNT; i++) {
            for (int k = 0; k < Player::BULLET_COUNT; k++) {
                if (player.bullets[k].is_destroyed) { // ignore collisions with dead bullets
                    continue;
                }

                if (asteroids[i].is_destroyed) { // ignore collisions with dead asteroids
                    continue;
                }

                sf::Vector2f difference = sf::Vector2f(
                    player.bullets[k].position_x - asteroids[i].position_x,
                    player.bullets[k].position_y - asteroids[i].position_y
                );

                float difference_mag = utils_get_length(difference);
                float max_distance = Bullet::RADIUS + Asteroid::RADIUS;

                // "if the bullets's radius is intersecting the asteroid's radius"
                if (difference_mag <= max_distance) {
                    player.bullets[k].is_destroyed = true;
                    asteroids[i].is_destroyed = true;
                    sound_player.setBuffer(asteroid_death);
                    sound_player.play();
                }
            }
        }

        window.display();
    }

    return 0;
}
