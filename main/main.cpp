#include <SFML/Graphics.hpp>
#include <iostream>
#include "resources.h"
#include "utils.h"
#include "startscreen.h"
#include "Game.h"

using namespace sf;
using namespace std;

int main() {
    if (!Resources::loadResources()) {
        cerr << "ERROR: Failed to load game resources!" << endl;
        return -1;
    }

    double live = 3;
    double highScore = loadHighScore();

    while (true) {
        RenderWindow start(VideoMode(1000, 540), "start");
        if (!showStartScreen(start)) break;
        start.close();

        bool restart = true;
        while (restart) {
            Game game(live, highScore);
            restart = game.run();
        }
    }

    return 0;
}