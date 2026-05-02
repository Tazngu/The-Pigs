#pragma once
#include "gameTextures.h"
#include<SFML/Graphics.hpp>
#include "Block.h"
#include "pushableBlock.h"
#include <vector>

using namespace sf;
using namespace std;

class PLAYERS {
private:
    Sprite body;
    Vector2f speed;
    float jumpHeight;
    float moveSpeed;
    int playerNumber;
    float pushSpeed;
    float NmoveSpeed;

    PlayerAnimation* currentAni;
    int currentFrame;
    float animationTimer;
    bool facingRight;

    PlayerAnimation idleAni;
    PlayerAnimation runAni;
    PlayerAnimation jumpAni;
    PlayerAnimation deathAni;

public:
    bool isMoving;
    bool isOnGround;
    bool isPushing;
    bool isDead;
    float offGroundTime = 0;

    PLAYERS(int playerNum, Vector2f startPos);
    void updatePlayer(float deltaTime);
    void movement(vector<Block>& blocks, vector<pushableBlock>& pblocks);
    void applyGravity(float gravity, float deltaTime);
    void draw(RenderWindow& window);

    FloatRect getBound();
    Vector2f getPos();
    void setPos(Vector2f pos);
    void setSpeed(Vector2f move);
    Vector2f getSpeed();
    void scale(float x, float y);
    void setPushing(bool pushing);
    int getNumb();
    bool getDead();
    void setDead(bool death);

    bool checkGround(vector<Block>& blocks, vector<pushableBlock>& pblocks);
    void setupAnis();
    void updateAnimation(float deltaTime);
    void switchAni(PlayerAnimation& newAni);
    void updateFacingDirection();
};