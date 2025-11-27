#include "startscreen.h"
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

using namespace sf;

bool showStartScreen(RenderWindow& window) {
    Texture cr;
    if (!cr.loadFromFile("cr.png")) {
        std::cerr << "ERROR: Failed to load cr.png for start screen!" << std::endl;
        return false;
    }
    cr.setSmooth(true);
    Sprite carracing(cr);

    float sx = window.getSize().x / (float)cr.getSize().x;
    float sy = window.getSize().y / (float)cr.getSize().y;
    carracing.setScale(sx, sy);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return false;
            }
            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Enter)
                return true;
        }
        window.clear();
        window.draw(carracing);
        window.display();
    }
    return false;
}