#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;
using namespace sf;

class levelMenu {
private:
    int levelOption;
    Font font;
public:
    Text levelOptions[3];
    Text diffOptions[3];
    Text Esc;
    levelMenu(float screenWidth, float screenHeight);
    void draw(RenderWindow& window);
    void levelUp();
    void levelDown();
    int getSelected() { 
        return levelOption; 
    }
    void reset() {
        levelOptions[levelOption].setCharacterSize(40);
        levelOption = 0;
        levelOptions[levelOption].setCharacterSize(50);
    }
};