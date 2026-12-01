// "why does this header file exist?"
// well, it turns out SFML 2.5.1 lacks a lot of math utilities that I need.
// either that, or I couldn't find documentation for them.
// I dunno -- either way I wrote my own small math utility header + cpp file, which is what this is.

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include "SFML/System/Vector2.hpp"

static const float PI = 3.14159265358979323846f;

sf::Vector2f utils_get_normalized(sf::Vector2f &vector);
sf::Vector2f utils_get_direction(sf::Vector2f &a, sf::Vector2f &b);
sf::Vector2f utils_get_direction(float ax, float ay, float bx, float by);
float utils_get_length(sf::Vector2f &vector);

#endif
