#include "levelMenu.h"
#include "gameTextures.h"

levelMenu::levelMenu(float screenWidth, float screenHeight) 
{
    font = gTextures.fontKarmaFuture;
    levelOption = 0;

    float centerX = screenWidth / 8.0f;
    float startY = screenHeight / 1.5678f;
    float spacing = screenHeight / 1.8f;

    Esc.setFont(font);
    Esc.setFillColor(Color::Black);
    Esc.setOutlineColor(Color::White);
    Esc.setOutlineThickness(3);
    Esc.setCharacterSize(30);
    Esc.setPosition(20.5 * 64, 13 * 64 - 20);
    Esc.setString("Esc to return");

    for (int i = 0; i < 3; i++) {
        levelOptions[i].setFont(font);
        levelOptions[i].setFillColor(Color(0, 0, 0));
        levelOptions[i].setOutlineThickness(5);
        levelOptions[i].setOutlineColor(Color(255, 255, 255));
        levelOptions[i].setCharacterSize(40);
        levelOptions[i].setPosition(centerX + (i * spacing), startY );
        diffOptions[i].setFont(font);
        diffOptions[i].setOutlineThickness(5);
        diffOptions[i].setOutlineColor(Color(255, 255, 255));
        diffOptions[i].setCharacterSize(60);
        diffOptions[i].setPosition(centerX + (i * spacing), startY - 400);

    }

    levelOptions[0].setString("Level 1");
    levelOptions[1].setString("Level 2");
    levelOptions[2].setString("Level 3");
    diffOptions[0].setString("Easy");
    diffOptions[0].setFillColor(Color(58, 95, 205));
    diffOptions[1].setString("Medium");
    diffOptions[1].setFillColor(Color(238, 201, 0));
    diffOptions[2].setString("Hard");
    diffOptions[2].setFillColor(Color(205, 51, 51));

    levelOptions[levelOption].setCharacterSize(50);
}

void levelMenu::draw(RenderWindow& window) 
{
    for (int i = 0; i < 3; i++) {
        window.draw(levelOptions[i]);
        window.draw(diffOptions[i]);
    }
    window.draw(Esc);
}

void levelMenu::levelUp() 
{
    levelOptions[levelOption].setCharacterSize(40);
    levelOption--;
    if (levelOption < 0) levelOption = 2;
    levelOptions[levelOption].setCharacterSize(50);
}

void levelMenu::levelDown() 
{
    levelOptions[levelOption].setCharacterSize(40);
    levelOption++;
    if (levelOption > 2) levelOption = 0;
    levelOptions[levelOption].setCharacterSize(50);
}
