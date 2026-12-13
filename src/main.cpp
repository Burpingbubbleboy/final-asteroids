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
static const int INITIAL_ASTEROID_COUNT = 4;
static const int NON_FRAGMENT_SCORE = 100;
static const int FRAGMENT_SCORE = 50;
static const int TINY_FRAGMENT_SCORE = 30;
static const float TIME_TO_RESTART = 3.0f;
static const float TIME_TO_RESPAWN = 2.5f;

struct FragmentAsteroidData {
    const float SPEED_MULTIPLIER = 1.4;
    const float SIZE_MULTIPLIER = 0.45;
    float pos_x;
    float pos_y;
};

struct TinyFragmentAsteroidData {
    const float SPEED_MULTIPLIER = 1.75;
    const float SIZE_MULTIPLIER = 0.25;
    float pos_x;
    float pos_y;
};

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

    // load font and text for score
    sf::Font font;
    if (!font.loadFromFile("fonts/doto.ttf")) {
        return -1;
    }

    sf::Text restart_disply("progressing...", font, 50);
    restart_disply.setPosition(0.0f, 50.0f);
    sf::Text score_display("score: 0", font, 50);

    // score and scaling, basically. im leaving this comment to separate it and make the code look pretty-ish to me
    int current_score = 0;
    int restart_count = 0;

    // big beefy gaming PCs are able to run the game at like 10k frames per second
    // naturally, deltaTime stops being measurable as a result.
    window.setFramerateLimit(999);

    // setup gameplay objects
    Player player = Player::create();

    std::vector<FragmentAsteroidData> fragmentAsteroids(3);
    std::vector<TinyFragmentAsteroidData> tinyFragmentAsteroids(3);
    std::vector<Asteroid> asteroids;
    for (int i = 0; i < INITIAL_ASTEROID_COUNT; i++) {
        asteroids.push_back(Asteroid::create(player, 1.0f, 1.0f, Asteroid::NON_FRAGMENT));
    }

    sf::Clock deltaClock = sf::Clock();

    // variables used to keep track of restarting the game when all the asteroids are gone
    bool is_restarting = false;
    float current_time_to_restart = 0.0f;
    float current_time_to_respawn = 0.0f;

	// I don't know what's going on with the spacing in this loop, but my IDE is making the cursor jump
	// wayyyy to the left while writing code inside here. why?
    while (window.isOpen()) {
        sf::Event event;
        std::size_t asteroid_count = asteroids.size();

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

        // so from here, we just want to ignore EVERYTHING if the player is dead
        if (player.is_dead) {
            current_time_to_respawn += deltaTime;
            if (current_time_to_respawn < TIME_TO_RESPAWN) {
                continue;
            }

            asteroids.clear();

            for (int i = 0; i < INITIAL_ASTEROID_COUNT; i++) {
                asteroids.push_back(Asteroid::create(player, 1.0f, 1.0f, Asteroid::NON_FRAGMENT));
            }

            player.position_x = 400.0f;
            player.position_y = 300.0f;
            player.velocity_x = 0.0f;
            player.velocity_y = 0.0f;
            player.rotation_direction = 0;
            player.input_direction = 0;
            player.is_dead = false;
            restart_count = 0;
            current_score = 0;
            is_restarting = false;
            current_time_to_restart = 0.0f;
            current_time_to_respawn = 0.0f;

            continue;
        }

        for (std::size_t i = 0; i < asteroid_count; i++) {
            asteroids.at(i).update(deltaTime);
        }

        player.update(deltaTime);

        // just update the score display string here
        score_display.setString("score: " + std::to_string(current_score));

        if (asteroids.size() == 0) {
            is_restarting = true;
        }

        if (is_restarting) {
            current_time_to_restart += deltaTime;
            if (current_time_to_restart >= TIME_TO_RESTART) {

                restart_count++;

                for (int i = 0; i < INITIAL_ASTEROID_COUNT + restart_count; i++) {
                    asteroids.push_back(Asteroid::create(player, 1.0f, 1.0f, Asteroid::NON_FRAGMENT));
                }

                player.position_x = 400.0f;
                player.position_y = 300.0f;
                player.velocity_x = 0.0f;
                player.velocity_y = 0.0f;
                is_restarting = false;
                current_time_to_restart = 0.0f;
            }
        }

        /*
         * ==========================================================================================================
         * hot loop drawing
         * ==========================================================================================================
         */

        window.clear(sf::Color::Black);

        for (std::size_t i = 0; i < asteroid_count; i++) {
            asteroids.at(i).draw(window);
        }

        player.draw(window);

        // draw text on top
        window.draw(score_display);
        if (is_restarting) {
            window.draw(restart_disply);
        }

        /*
         * ==========================================================================================================
         * hot loop collision detection
         * ==========================================================================================================
         */

        // check player vs asteroid collision
        for (std::size_t i = 0; i < asteroid_count; i++) {
            if (asteroids.at(i).is_destroyed) { // ignore collision with dead asteroids
                continue;
            }

            sf::Vector2f difference = sf::Vector2f(
                player.position_x - asteroids.at(i).position_x,
                player.position_y - asteroids.at(i).position_y
            );

            // so, unfortunately SFML 2.5.1 doesn't have a built in way to take the magnitude/length of a vector?????
            float difference_mag = utils_get_length(difference);
            float max_distance = Player::RADIUS + asteroids.at(i).get_radius();

            // "if the player's radius is intersecting the asteroid's radius"
            if (difference_mag <= max_distance) {
                player.is_dead = true;
                sound_player.setBuffer(player_death);
                sound_player.play();
            }
        }

        // check bullet vs asteroid collision
        for (std::size_t i = 0; i < asteroid_count; i++) {
            for (int k = 0; k < Player::BULLET_COUNT; k++) {
                if (player.bullets[k].is_destroyed) { // ignore collisions with dead bullets
                    continue;
                }

                if (asteroids.at(i).is_destroyed) { // ignore collisions with dead asteroids
                    continue;
                }

                sf::Vector2f difference = sf::Vector2f(
                    player.bullets[k].position_x - asteroids.at(i).position_x,
                    player.bullets[k].position_y - asteroids.at(i).position_y
                );

                float difference_mag = utils_get_length(difference);
                float max_distance = Bullet::RADIUS + asteroids.at(i).get_radius();

                // "if the bullets's radius is intersecting the asteroid's radius"
                if (difference_mag <= max_distance) {
                    player.bullets[k].is_destroyed = true;
                    asteroids.at(i).is_destroyed = true; // marks for removal
                    sound_player.setBuffer(asteroid_death);
                    sound_player.play();
                }
            }
        }

        /*
         * ==========================================================================================================
         * after hot loop cleanup (does asteroid-y things)
         * ==========================================================================================================
         */

        fragmentAsteroids.clear();
        tinyFragmentAsteroids.clear();

        // if an asteroid has been destroyed, look at what it's supposed to turn into,
        // and begin the creation process for fragments and such.
        // also gain score.
        for (std::size_t i = 0; i < asteroids.size(); i++) {
            if (asteroids.at(i).is_destroyed) {

                switch(asteroids.at(i).state) {
                    case Asteroid::NON_FRAGMENT: {
                        FragmentAsteroidData data;
                        data.pos_x = asteroids.at(i).position_x;
                        data.pos_y = asteroids.at(i).position_y;
                        fragmentAsteroids.push_back(data);
                        current_score += NON_FRAGMENT_SCORE;
                        break;
                    }
                    case Asteroid::FRAGMENT: {
                        TinyFragmentAsteroidData data;
                        data.pos_x = asteroids.at(i).position_x;
                        data.pos_y = asteroids.at(i).position_y;
                        tinyFragmentAsteroids.push_back(data);
                        current_score += FRAGMENT_SCORE;
                        break;
                    }
                    case Asteroid::TINY_FRAGMENT: {
                        // (do nothing except update score and just destroy yourself)
                        current_score += TINY_FRAGMENT_SCORE;
                        break;
                    }
                }

                asteroids.erase(asteroids.begin() + i);
                i = -1; // so this actually wraps around to the max unsigned value, but then we increment it anyway
            }
        }

        // okay great now go ahead and add those new asteroids to the asteroid vector
        for (std::size_t i = 0; i < fragmentAsteroids.size(); i++) {
            for (int k = 0; k < 3; k++) { // creates three fragments
                asteroids.push_back(
                    Asteroid::create(
                        player,
                        fragmentAsteroids.at(i).SIZE_MULTIPLIER,
                        fragmentAsteroids.at(i).SPEED_MULTIPLIER,
                        fragmentAsteroids.at(i).pos_x,
                        fragmentAsteroids.at(i).pos_y,
                        Asteroid::FRAGMENT
                    )
                );
            }
        }

        for (std::size_t i = 0; i < tinyFragmentAsteroids.size(); i++) {
            for (int k = 0; k < 2; k++) { // creates two fragments
                asteroids.push_back(
                    Asteroid::create(
                        player,
                        tinyFragmentAsteroids.at(i).SIZE_MULTIPLIER,
                        tinyFragmentAsteroids.at(i).SPEED_MULTIPLIER,
                        tinyFragmentAsteroids.at(i).pos_x,
                        tinyFragmentAsteroids.at(i).pos_y,
                        Asteroid::TINY_FRAGMENT
                    )
                );
            }
        }

        window.display();
    }

    return 0;
}
