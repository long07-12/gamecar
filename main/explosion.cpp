#include "explosion.h"
#include "resources.h"

using namespace sf;

Explosion::Explosion() : exploding(false) {
    bomb.setTexture(Resources::bombTex);
}

void Explosion::start(const Vector2f& position) {
    exploding = true;
    explosionClock.restart();
    bomb.setPosition(position.x - 40, position.y);
}

void Explosion::update() {
    if (!exploding) return;

    float elapsed = explosionClock.getElapsedTime().asSeconds();
    float timePerFrame = DURATION / FRAME_COUNT;
    int currentFrame = static_cast<int>(elapsed / timePerFrame);

    if (currentFrame < FRAME_COUNT) {
        int bframeX = currentFrame * 130;
        bomb.setTextureRect(IntRect(bframeX, 265, 130, 130));
    }
    else {
        exploding = false;
    }
}

void Explosion::draw(RenderWindow& window) const {
    if (exploding) {
        window.draw(bomb);
    }
}

bool Explosion::isExploding() const {
    return exploding;
}

float Explosion::getElapsedTime() const {
    return explosionClock.getElapsedTime().asSeconds();
}