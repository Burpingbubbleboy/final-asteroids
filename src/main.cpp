#include "SFML/Graphics/ConvexShape.hpp"
#include "SFML/System/Time.hpp"
#include "asteroid.h"
#include "player.h"
#include <SFML/Graphics.hpp>

// notes for self:
// -----------------
// use `make linux` to buld for linux. run it as you already know how to.
// note that the linux build depends on everything inside lib-linux.
//
// use `make windows` to build for windows. run it with wine and it should work.
// note that the windows build depends on everything in the build folder except the linux stuff mentioned.
//
// notes for grader/professor:
// -----------------------------
// there's a 50/50 chance I downloaded the wrong/outdated binaries for windows and it'll magically crash at runtime
// this is possible because I didn't actually use visual studio code nor nuget for this.
// I use linux on my home computer, and I have no idea how to use C++ package managers outside of Visual Studio.
//
// ai use disclosure
// --------------------------
// ai was used to:
// - help me make the Makefile
// - help me make the compile_commands.json (generated with the `bear` tool)
// - figure out where to put .dll and .so files (and where to even find them)
// - remind me of how .cpp and .h files interact so this project could be multi-file
// - figure out how to declare a static const float for a struct (who decided it couldn't be done in header files without constexpr?)

int main()
{
    // setup window
    sf::RenderWindow window(
        sf::VideoMode(800, 600),
        "Asteroids"
    );

    // setup gameplay objects
    Player player = Player::create();
    Asteroid asteroid = Asteroid::create();

    player.update();
    asteroid.update();

    sf::Clock deltaClock = sf::Clock();
    sf::Time currentTime{};
	sf::Time previousTime{};
	sf::Time deltaTime{};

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
        }

        /*
        * hot loop deltaTime calculations
        */
  		sf::Time currentTime = deltaClock.getElapsedTime(); // time is given as... well, Time.
  		sf::Time deltaTime = currentTime - previousTime; // deltaTime is made from... well, Time - Time.
  		int deltaTimeMS = deltaTime.asMilliseconds(); // convert deltaTime to milliseconds to have an easier time applying it to core components of the game


  		// deltaTime isn't strictly the "time since last frame". it's more of an accumulator to have a fixed update interval.
        // I am extrodinarily lAzY and don't want to worry about having to propagate deltaTime everywhere
        // so everything is getting locked to whatever 9 means in this context. including rendering.
  		if (deltaTimeMS <= 9) {
 			continue;
  		}

        window.clear(sf::Color::Blue);

        // testing
        /*
        float offset_x = 100.0f;
        float offset_y = 100.0f;

        sf::ConvexShape test_shape{};
        test_shape.setPointCount(3);
        test_shape.setPoint(0, sf::Vector2f(50.0f + offset_x, 0.0f + offset_y));
        test_shape.setPoint(1, sf::Vector2f(0.0f + offset_x, 15.0f + offset_y));
        test_shape.setPoint(2, sf::Vector2f(0.0f + offset_x, -15.0f + offset_y));

        window.draw(test_shape);
        */

        player.draw(window);

        window.display();
    }

    return 0;
}
