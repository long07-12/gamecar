#include "player.h"
#include "resources.h"
#include <SFML/Window/Keyboard.hpp>

using namespace sf;

Player::Player() {
    car.setTexture(Resources::carTex);
    car.setScale(0.3f, 0.3f);
    car.setPosition(290, 380);
    carWidth = car.getGlobalBounds().width;
    carHeight = car.getGlobalBounds().height;
}

void Player::handleMovement() {
    if (Keyboard::isKeyPressed(Keyboard::Up) && car.getPosition().y > TOP_BOUND)
        car.move(0, -ySpeed);

    if (Keyboard::isKeyPressed(Keyboard::Down) && car.getPosition().y + carHeight < 580)
        car.move(0, ySpeed);

    if (Keyboard::isKeyPressed(Keyboard::Left) && car.getPosition().x > LEFT_BOUND)
        car.move(-xSpeed, 0);

    if (Keyboard::isKeyPressed(Keyboard::Right) && car.getPosition().x < RIGHT_BOUND)
        car.move(xSpeed, 0);
}

void Player::draw(RenderWindow& window) const {
    window.draw(car);
}

FloatRect Player::getGlobalBounds() const {
    return car.getGlobalBounds();
}

FloatRect Player::getCollisionBounds() const {
    FloatRect bounds = car.getGlobalBounds();
    bounds.left += 40;
    bounds.top += 60;
    bounds.width -= 80;
    bounds.height -= 60;
    return bounds;
}

Vector2f Player::getPosition() const {
    return car.getPosition();
}

void Player::resetPosition() {
    car.setPosition(290, 380);
}