#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "player.h"
#include "enemy.h"
#include "gas.h"
#include "explosion.h"
#include "UI.h" 

class Game {
private:
    sf::RenderWindow window;

    sf::Sprite road;
    Player player;
    Enemy enemies[6];
    Gas gas;
    Explosion explosion;
    sf::Sound crashSound;

    double score = 0;
    double& live;
    double& highScore;
    bool paused = false;

    struct SpeedMilestone {
        double score = 0.0;           
        float multiplier = 1.0f;      
        std::string message;
        bool triggered = false;
    };
    SpeedMilestone milestones[3];

    GameUI ui; 
    sf::Clock milestoneClock;
    bool showMilestone = false;

    void handleInput();
    void updateLogic();
    void updateUI(); 
    void checkMilestones(float& speedMultiplier);
    bool checkCollisions();
    void render();

public:
    Game(double& currentLive, double& currentHighScore);
    bool run();
};

#endif 