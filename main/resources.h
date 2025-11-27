#ifndef RESOURCES_HPP
#define RESOURCES_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

namespace Resources {
    extern sf::Font myfont;
    extern sf::Texture roadTex, carTex, gasTex, bombTex;
    extern sf::Texture enemyTex[6];
    extern sf::Music music;
    extern sf::SoundBuffer crashBuffer;

    bool loadResources();
}

#endif 
