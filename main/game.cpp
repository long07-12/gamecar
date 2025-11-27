#include "Game.h"
#include "resources.h"
#include "utils.h"
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace sf;
using namespace std;



void Game::handleInput() {
    Event e;
    while (window.pollEvent(e)) {
        if (e.type == Event::Closed) {
            Resources::music.stop();
            window.close();
        }
        if (e.type == Event::KeyPressed && e.key.code == Keyboard::P) {
            paused = !paused;
            if (paused) Resources::music.pause(); else Resources::music.play();
        }
    }
}

void Game::checkMilestones(float& speedMultiplier) {
    speedMultiplier = 1.0f;
    for (auto& m : milestones) {
        if (score >= m.score) {
            speedMultiplier = m.multiplier;
            if (!m.triggered) {
                ui.showMilestoneMessage(m.message); 

                milestoneClock.restart();
                showMilestone = true;
                m.triggered = true;
            }
        }
    }
}

bool Game::checkCollisions() {
    
    
    if (player.getCollisionBounds().intersects(gas.getCollisionBounds())) {
        score += 5;
        gas.resetPosition();
    }

    for (int i = 0; i < 6; i++) {
        if (player.getCollisionBounds().intersects(enemies[i].getCollisionBounds())) {
            Resources::music.pause();
            crashSound.play();

            if (score > highScore) {
                highScore = score;
                saveHighScore(highScore);
            }
            live--;

            explosion.start(player.getPosition());
            return true;
        }
    }
    return false;
}

void Game::updateLogic() {
    player.handleMovement();
    score += 0.01;

    float speedMultiplier = 1.0f;
    checkMilestones(speedMultiplier);

    for (int i = 0; i < 4; i++) {
        enemies[i].update(speedMultiplier);
    }
    gas.update();
    checkCollisions();
}

void Game::updateUI() {
    ui.update(score, live, highScore); 
}

void Game::render() {
    window.clear();
    window.draw(road);
    gas.draw(window);
    for (int i = 0; i < 5; i++) enemies[i].draw(window);

    if (explosion.isExploding()) {
        explosion.update();
        explosion.draw(window);
    }
    else {
        player.draw(window);
    }

    ui.draw(window, paused, showMilestone, milestoneClock); 

    if (showMilestone && milestoneClock.getElapsedTime().asSeconds() >= 2.0f) {
        showMilestone = false;
    }

    window.display();
}

Game::Game(double& currentLive, double& currentHighScore)
    : window(VideoMode(1000, 540), "Car Racing"), live(currentLive), highScore(currentHighScore),
    crashSound(Resources::crashBuffer) {

    window.setFramerateLimit(110);
    srand((unsigned int)time(NULL));

    road.setTexture(Resources::roadTex);
    road.setScale(1000.0f / Resources::roadTex.getSize().x, 540.0f / Resources::roadTex.getSize().y);

    for (int i = 0; i < 6; i++) {
        enemies[i].initialize(i);
    }

    milestones[0] = { 20.0, 1.5f, "Speed Up!", false };
    milestones[1] = { 50.0, 2.0f, "Speed Up Again!", false };
    milestones[2] = { 70.0, 2.5f, "Maximum Speed!", false };

    

    Resources::music.play();
}

bool Game::run() {
    while (window.isOpen()) {
        handleInput();

        if (live <= 0) {
            Texture go;
            if (go.loadFromFile("gameover.png")) {
                Sprite gameover(go);
                gameover.setScale(1000.0f / go.getSize().x, 540.0f / go.getSize().y);
                Clock timer;
                while (window.isOpen() && timer.getElapsedTime().asSeconds() < 3.f) {
                    window.clear();
                    window.draw(gameover);
                    window.display();
                }
            }
            Resources::music.stop();
            live = 3;
            window.close();
            return false;
        }

        if (explosion.isExploding()) {
            explosion.update();
            if (!explosion.isExploding()) {
                Resources::music.play();
                player.resetPosition();
                for (int i = 0; i < 6; i++) { enemies[i].reset(); }
                return true;
            }
        }

        if (!paused && !explosion.isExploding()) {
            updateLogic();
        }

        updateUI(); 
        render();
    }
    return false;
}