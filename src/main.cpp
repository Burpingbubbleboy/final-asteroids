#include "SFML/System/Time.hpp"
#include "asteroid.h"
#include "player.h"
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>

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
// there's a 50/50 chance I downloaded the wrong/outdated binaries for windows and it'll magically crash at runtime
// this is possible because I didn't actually use visual studio code nor nuget for this.
// I use linux on my home computer, and I have no idea how to use C++ package managers outside of Visual Studio.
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
static const int WINDOW_WIDTH = 800;
static const int WINDOW_HEIGHT = 600;

int main()
{
    // setup window
    sf::RenderWindow window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Asteroids"
    );

    std::srand(std::time(nullptr));

    // big beefy gaming PCs are able to run the game at like 10k frames per second
    // naturally, deltaTime stops being measurable
    window.setFramerateLimit(999);

    // setup gameplay objects
    Player player = Player::create();
    Asteroid asteroid = Asteroid::create();

    sf::Clock deltaClock = sf::Clock();

	// I don't know what's going on with the spacing in this loop, but my IDE is making the cursor jump
	// wayyyy to the left while writing code inside here. why?
    while (window.isOpen()) {
        sf::Event event;

        /*
         * hot loop input handling
         */
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            player.update_input(event);
        }

        /*
         * hot loop updating
         */
        float deltaTime = deltaClock.restart().asSeconds();

        window.clear(sf::Color::Black);

        asteroid.draw(window);
        player.draw(window);
        asteroid.update(deltaTime);
        player.update(deltaTime);

        window.display();
    }

    return 0;
}
