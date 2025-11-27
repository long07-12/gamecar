#ifndef GAS_HPP
#define GAS_HPP

#include <SFML/Graphics.hpp>

class Gas {
private:
    sf::Sprite gas;
    int lanePositions[6] = { 80, 190, 300, 410, 500, 600 };

public:
    Gas();
    void update();
    void draw(sf::RenderWindow& window) const;
    void resetPosition();
    sf::FloatRect getGlobalBounds() const;
    sf::FloatRect getCollisionBounds() const;
};

#endif 