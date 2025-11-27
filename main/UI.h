#ifndef GAME_UI_HPP
#define GAME_UI_HPP

#include <SFML/Graphics.hpp>
#include <string>

class GameUI {
private:
    sf::Text myscore, mylive, sscore, slive, shigh, myhigh, pauseText;
    sf::Text milestoneText;

    void setupText(sf::Text& t, const std::string& str, sf::Color color, float yPos);

public:
    GameUI();
    void update(double score, double live, double highScore);
    void draw(sf::RenderWindow& window, bool isPaused, bool showMilestone, sf::Clock& milestoneClock);
    void showMilestoneMessage(const std::string& message);
};

#endif 