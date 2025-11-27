#include "enemy.h"
#include "resources.h"
#include <cstdlib>
#include <ctime>

using namespace sf;

Enemy::Enemy() : currentSpeed(0), laneIndex(0) {
}

void Enemy::initialize(int index) {
    laneIndex = index;
    car.setTexture(Resources::enemyTex[laneIndex]);
    car.setScale(0.3f, 0.3f);
    reset();
}

void Enemy::reset() {
    currentSpeed = rand() % 6 + 1;
    car.setPosition(lanePositions[laneIndex], -car.getGlobalBounds().height - 50);
}

void Enemy::update(float speedMultiplier) {
    float movement = (currentSpeed * speedMultiplier) / 3.0f + 0.5f;
    car.move(0, movement);

    if (car.getPosition().y >= 550) {
        reset();
    }
}

void Enemy::draw(RenderWindow& window) const {
    window.draw(car);
}

FloatRect Enemy::getGlobalBounds() const {
    return car.getGlobalBounds();
}

FloatRect Enemy::getCollisionBounds() const {
    FloatRect bounds = car.getGlobalBounds();
    bounds.left += 20;
    bounds.top += 60;
    bounds.width -= 50;
    bounds.height -= 80;
    return bounds;
}