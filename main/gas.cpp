#include "gas.h"
#include "resources.h"
#include <cstdlib>

using namespace sf;

Gas::Gas() {
    gas.setTexture(Resources::gasTex);
    gas.setScale(0.15f, 0.15f);
    resetPosition();
}

void Gas::resetPosition() {
    int gasposrand = rand() % 6;
    gas.setPosition(lanePositions[gasposrand], -gas.getGlobalBounds().height);
}

void Gas::update() {
    gas.move(0, 2.0f);
    if (gas.getPosition().y > 540) {
        resetPosition();
    }
}

void Gas::draw(RenderWindow& window) const {
    window.draw(gas);
}
sf::FloatRect Gas::getCollisionBounds() const {
    sf::FloatRect bounds = gas.getGlobalBounds();

    float reductionX = bounds.width * 0.3f;
    float reductionY = bounds.height * 0.3f;

    bounds.left += reductionX / 2.0f;
    bounds.top += reductionY / 2.0f;
    bounds.width -= reductionX;
    bounds.height -= reductionY;

    return bounds;
}

FloatRect Gas::getGlobalBounds() const {
    return gas.getGlobalBounds();
}