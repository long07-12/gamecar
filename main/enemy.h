#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <SFML/Graphics.hpp>

class Enemy {
private:
    sf::Sprite car;
    int currentSpeed;
    int laneIndex;
    int lanePositions[6] = { 80, 190, 300, 410, 500, 600 };

public:
    Enemy();
    void initialize(int index);
    void update(float speedMultiplier);
    void draw(sf::RenderWindow& window) const;
    void reset();
    sf::FloatRect getGlobalBounds() const;
    sf::FloatRect getCollisionBounds() const;
};

#endif 