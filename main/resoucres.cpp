#include "resources.h"
#include <iostream>

using namespace sf;
using namespace std;

namespace Resources {
    Font myfont;
    Texture roadTex, carTex, gasTex, bombTex;
    Texture enemyTex[6];
    Music music;
    SoundBuffer crashBuffer;
}

bool Resources::loadResources() {
    if (!Resources::myfont.loadFromFile("ab.ttf")) return false;
    if (!Resources::roadTex.loadFromFile("road.png")) return false;
    if (!Resources::carTex.loadFromFile("car.png")) return false;
    if (!Resources::gasTex.loadFromFile("gas.png")) return false;
    if (!Resources::bombTex.loadFromFile("bomb.png")) return false;

    for (int i = 0; i < 6; i++) {
        string name = to_string(i + 1) + ".png";
        if (!Resources::enemyTex[i].loadFromFile(name)) return false;
        Resources::enemyTex[i].setSmooth(true);
    }

    if (!Resources::music.openFromFile("car-running.wav")) return false;
    if (!Resources::crashBuffer.loadFromFile("crash.wav")) return false;

    Resources::roadTex.setSmooth(true);
    Resources::carTex.setSmooth(true);
    Resources::gasTex.setSmooth(true);
    Resources::bombTex.setSmooth(true);
    Resources::music.setLoop(true);

    return true;
}