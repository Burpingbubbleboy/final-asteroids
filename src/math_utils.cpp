#include "math_utils.h"
#include "SFML/System/Vector2.hpp"
#include <cmath>

float utils_get_length(sf::Vector2f &vector) {
    return std::sqrt(vector.x * vector.x + vector.y * vector.y);
}

sf::Vector2f utils_get_normalized(sf::Vector2f &vector) {
    float length = utils_get_length(vector);
    return sf::Vector2f(
        vector.x / length,
        vector.y / length
    );
}

sf::Vector2f utils_get_direction(sf::Vector2f &a, sf::Vector2f &b) {
    return sf::Vector2f(
        a.x - b.x,
        a.y - b.y
    );
}

sf::Vector2f utils_get_direction(float ax, float ay, float bx, float by) {
    return sf::Vector2f(
        ax - bx,
        ay - by
    );
}
