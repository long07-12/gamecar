#include "UI.h"
#include "resources.h"
#include "utils.h"

using namespace sf;
using namespace std;

void GameUI::setupText(Text& t, const string& str, Color color, float yPos) {
    t.setFont(Resources::myfont);
    t.setString(str);
    t.setCharacterSize(20);
    t.setFillColor(color);
    t.setPosition(780, yPos);
}

GameUI::GameUI() {
    setupText(sscore, "Score: ", Color::Red, 100);
    setupText(mylive, "Live: ", Color::Blue, 150);
    setupText(shigh, "High: ", Color::Yellow, 200);

    myscore.setFont(Resources::myfont); myscore.setCharacterSize(20); myscore.setFillColor(Color::Red);
    slive.setFont(Resources::myfont); slive.setCharacterSize(20); slive.setFillColor(Color::Blue);
    myhigh.setFont(Resources::myfont); myhigh.setCharacterSize(20); myhigh.setFillColor(Color::Yellow);

    pauseText.setFont(Resources::myfont);
    pauseText.setString("PAUSED - Press P to resume");
    pauseText.setCharacterSize(30);
    pauseText.setFillColor(Color::Yellow);
    pauseText.setPosition(300, 250);

    milestoneText.setFont(Resources::myfont);
    milestoneText.setCharacterSize(40);
    milestoneText.setFillColor(Color::Green);
    milestoneText.setPosition(300, 200);
}

void GameUI::update(double score, double live, double highScore) {
    myscore.setString(s(score));
    myscore.setPosition(sscore.getPosition().x + sscore.getGlobalBounds().width + 10, sscore.getPosition().y);

    slive.setString(s(live));
    slive.setPosition(mylive.getPosition().x + mylive.getGlobalBounds().width + 10, mylive.getPosition().y);

    myhigh.setString(s(highScore));
    myhigh.setPosition(shigh.getPosition().x + shigh.getGlobalBounds().width + 10, shigh.getPosition().y);
}

void GameUI::showMilestoneMessage(const std::string& message) {
    milestoneText.setString(message);
}

void GameUI::draw(RenderWindow& window, bool isPaused, bool showMilestone, sf::Clock& milestoneClock) {
    window.draw(myscore);
    window.draw(sscore);
    window.draw(slive);
    window.draw(mylive);
    window.draw(shigh);
    window.draw(myhigh);

    if (isPaused) {
        window.draw(pauseText);
    }

    if (showMilestone) {
        if (milestoneClock.getElapsedTime().asSeconds() < 2.0f) {
            window.draw(milestoneText);
        }
    }
}