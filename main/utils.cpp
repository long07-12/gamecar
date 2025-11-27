#include "utils.h"
#include <sstream>
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

string s(double n) {
    stringstream ss;
    ss << fixed << setprecision(2) << n;
    return ss.str();
}

double loadHighScore() {
    ifstream file("highscore.txt");
    double hs = 0;
    if (file.is_open()) file >> hs;
    file.close();
    return hs;
}

void saveHighScore(double hs) {
    ofstream file("highscore.txt");
    if (file.is_open()) file << fixed << setprecision(2) << hs;
    file.close();
}