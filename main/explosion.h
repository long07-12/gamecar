#ifndef EXPLOSION_HPP
#define EXPLOSION_HPP

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>

class Explosion {
private:
    sf::Sprite bomb;
    sf::Clock explosionClock;
    bool exploding = false;
    const float DURATION = 1.0f;
    const int FRAME_COUNT = 5;

public:
    Explosion();
    void start(const sf::Vector2f& position);
    void update();
    void draw(sf::RenderWindow& window) const;
    bool isExploding() const;
    float getElapsedTime() const;
};

#endif 