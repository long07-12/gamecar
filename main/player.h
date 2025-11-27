#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Graphics.hpp>

class Player {
private:
    sf::Sprite car;
    float carWidth;
    float carHeight;
    const float xSpeed = 4.0f;
    const float ySpeed = 4.0f;

    const float LEFT_BOUND = 80.0f - 40.0f;
    const float RIGHT_BOUND = 600.0f + (300.0f * 0.3f) - 90.0f;
    const float TOP_BOUND = 50.0f;
    const float BOTTOM_BOUND = 480.0f;

public:
    Player();
    void handleMovement();
    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getGlobalBounds() const;
    sf::FloatRect getCollisionBounds() const;
    sf::Vector2f getPosition() const;
    void resetPosition();
};

#endif 