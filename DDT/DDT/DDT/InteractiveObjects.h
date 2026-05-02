#pragma once
#include <SFML/Graphics.hpp>
#include "playerMovement.h"
#include "Block.h"
#include "pushableBlock.h"
#include <vector>

using namespace sf;

class Button {
private:
    Sprite sprite;
    bool isPressed;
    int buttonID;
    string color;

public:
    Button(Vector2f position, Vector2f size, int id = 0);
    void setTexture(Texture& texture) { sprite.setTexture(texture); }
    void update(PLAYERS& player1, PLAYERS& player2, std::vector<pushableBlock>& pblocks);
    void draw(RenderWindow& window);
    bool getState() { return isPressed; }
    int getID() { return buttonID; }
    FloatRect getBounds() { return sprite.getGlobalBounds(); }
};

class Lever {
private:
    Sprite sprite;
    bool isActivated;
    int leverID;
    string color;

    bool wasFPressed;
    bool wasRControlPressed;

public:
    Lever(Vector2f position, Vector2f size, int id = 0);
    void setTexture(Texture& texture) { sprite.setTexture(texture); }
    void update(PLAYERS& player1, PLAYERS& player2);
    void draw(RenderWindow& window);
    bool getState() { return isActivated; }
    int getID() { return leverID; }
    void toggle() { isActivated = !isActivated; }
    FloatRect getBounds() { return sprite.getGlobalBounds(); }
};

class MovingBlock {
private:
    Sprite sprite;
    Vector2f startPos, endPos;
    float speed;
    bool isMoving;
    bool moveDirection;
    bool isHorizontal;
    bool carryPlayer;
    int blockID;
    int num;
    std::vector<int> controlledByButtons;
    std::vector<int> controlledByLevers;

public:
    MovingBlock(Vector2f start, Vector2f end, Vector2f size, float spd, bool horizontal, bool carry, int id = 0, int num = 1);
    void setTexture(Texture& texture) { sprite.setTexture(texture); }
    void addButtonControl(int buttonID) { controlledByButtons.push_back(buttonID); }
    void addLeverControl(int leverID) { controlledByLevers.push_back(leverID); }
    void update(float deltaTime, std::vector<Button>& buttons, std::vector<Lever>& levers);
    void draw(RenderWindow& window);
    FloatRect getBounds() { return sprite.getGlobalBounds(); }
    Vector2f getPosition() { return sprite.getPosition(); }
    Vector2f getSpeed();
    bool getCarryPlayer() { return carryPlayer; }
    int getID() { return blockID; }
    int getNum() { return num; }
    void setPosition(Vector2f pos) { sprite.setPosition(pos); }
    bool isHorizontalMove() { return isHorizontal; }
    bool isMovingMove() { return isMoving; }
    void setRotation(float angle) { sprite.setRotation(angle); }
    void setScale(float x, float y) { sprite.setScale(x, y); }
};

class Key {
private:
    Sprite sprite;
    int keyID;
    bool isCollected;
    FloatRect bounds;

public:
    Key(Vector2f position, int id = 0);
    void setTexture(Texture& texture) { sprite.setTexture(texture); }
    void update(PLAYERS& player1, PLAYERS& player2);
    void draw(RenderWindow& window);
    bool getCollected() { return isCollected; }
    int getID() { return keyID; }
    FloatRect getBounds() { return bounds; }
};