#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "playerMovement.h"
#include "Block.h"
#include "dangers.h"
#include "vacham.h"
#include "pushableBlock.h"
#include "InteractiveObjects.h" 
using namespace sf;
using namespace std;

class gameLevel {
private:
    Texture Player1;
    Texture Player2;
    Texture texPushableBlock;
    Texture texBlock;
    Texture texSaw;
    Texture texSpike;
    
    PLAYERS player1;
    PLAYERS player2;
    vector<Block> blocks;
    vector<Saw> saws;
    vector<Spikes> spikes;
    vector<pushableBlock> pblocks;

    vector<Button> buttons;
    vector<Lever> levers;
    vector<MovingBlock> movingBlocks;

    vector<Key> keys;
    bool levelCompleted;
    bool isOnWin = false;
    FloatRect winArea1;
    FloatRect winArea2;

    int leveltype;

    float deathTimer;
public:
    bool isPaused;
    bool GameOver;
    gameLevel(int levelNum);
    void load(int levelNum);
    void updateLevel(float deltaTime, bool isPaused);
    void drawLevel(RenderWindow& window);
    void resetLevel();

    void isDead(float deltaTime);
    void playerDeath(int playerNum);
    void drawPauseScreen(RenderWindow& window);

    bool getLevelCompleted() { return levelCompleted; }
    void setLevelCompleted(bool completed) { levelCompleted = completed; }
    bool getOnWin() { return isOnWin; }
    void setWinAreas(FloatRect area1, FloatRect area2) {
        winArea1 = area1;
        winArea2 = area2;
    }

    void resetPlayers() {
        player1.setDead(false);
        player2.setDead(false);
    }
};