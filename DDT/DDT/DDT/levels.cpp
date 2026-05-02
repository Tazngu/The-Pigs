#include "levels.h"
#include "gameTextures.h"
#include <iostream>

using namespace std;

gameLevel::gameLevel(int levelNum) : player1(1, Vector2f(0, 0)), player2(2, Vector2f(0, 0))
//khoi tao vi tri truoc roi sau day setpos trong tung level sau
{
    load(levelNum);
}

void gameLevel::resetLevel() {
    blocks.clear();
    saws.clear();
    spikes.clear();
    pblocks.clear();
    buttons.clear();    
    levers.clear();    
    movingBlocks.clear();
    GameOver = false;
    isPaused = false;
    levelCompleted = false;
    deathTimer = 0.0f;
    player1.setDead(false);
    player2.setDead(false);
    player1.setSpeed(Vector2f(0, 0));
    player2.setSpeed(Vector2f(0, 0));
    player1.isOnGround = false;
    player2.isOnGround = false;

    load(leveltype);
}

void gameLevel::load(int levelNum) {
    //don sach cac vat cua ban truoc day
    deathTimer = 0.0f;
    blocks.clear();
    saws.clear();
    spikes.clear();
    pblocks.clear();
    buttons.clear();
    levers.clear();
    movingBlocks.clear();
    keys.clear();
    GameOver = false;
    isPaused = false;

    leveltype = levelNum;

    player1.scale(2.5, 2.5);
    player2.scale(2.0, 2.0);

    // Setup level
    if (leveltype == 1) {
        int map1[14][24] =
        {
            {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,1,1,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,1,1,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,1},
            {1,0,0,0,0,1,0,1,1,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1},
            {1,1,1,0,0,1,0,0,0,0,0,1,1,1,1,1,0,0,1,1,0,0,0,1},
            {1,0,0,0,0,1,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1},
            {1,1,0,1,1,1,1,1,1,1,1,1,1,0,0,0,1,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,1,1,1,1,1,1,0,1},
            {1,0,0,0,0,0,1,1,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,1,1,1,0,0,0,0,0,0,1,1,1,1,0,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1},
            {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        };
        for (int i = 0; i < 14; i++) {
            for (int j = 0; j < 24; j++) {
                if (map1[i][j] == 1) {
                    Block block(Vector2f(64 * j, 64 * i));
                    block.texture(gTextures.block);
                    blocks.push_back(block);
                }
            }
        }

        pushableBlock pBlock1(Vector2f(512, 576));
        pBlock1.texture(gTextures.pushableBlock);
        pBlock1.scale(0.8, 0.8);
        pblocks.push_back(pBlock1);

        pushableBlock pBlock2(Vector2f(896, 320));
        pBlock2.texture(gTextures.pushableBlock);
        pBlock2.scale(0.8, 0.8);
        pblocks.push_back(pBlock2);

        Saw saw1(Vector2f(1248, 736), 128, 2);
        saw1.scale(1, 1);
        saw1.texturesaw(gTextures.saw);
        saws.push_back(saw1);

        buttons.push_back(Button(Vector2f(640, 816), Vector2f(64, 16), 1));
        buttons.push_back(Button(Vector2f(832, 688), Vector2f(64, 16), 2));
        buttons.push_back(Button(Vector2f(1024, 496), Vector2f(64, 16), 3));
        buttons.push_back(Button(Vector2f(1408, 240), Vector2f(64, 16), 3));

        levers.push_back(Lever(Vector2f(64, 64), Vector2f(64, 64), 4));

        movingBlocks.push_back(MovingBlock(Vector2f(1072, 640), Vector2f(1072, 704), Vector2f(128, 32), 100.0f, false, true, 1, 1));
        movingBlocks[0].setTexture(gTextures.redM2);
        movingBlocks[0].setRotation(90);
        movingBlocks.push_back(MovingBlock(Vector2f(128, 720), Vector2f(128, 512), Vector2f(64, 32), 100.0f, true, true, 2, 1));
        movingBlocks[1].setTexture(gTextures.blueM1);
        movingBlocks.push_back(MovingBlock(Vector2f(192, 128), Vector2f(192, -32), Vector2f(128, 32), 100.0f, true, true, 3, 2));
        movingBlocks[2].setTexture(gTextures.greenM2);
        movingBlocks.push_back(MovingBlock(Vector2f(960, 128), Vector2f(1216, 128), Vector2f(128, 32), 100.0f, true, true, 4, 1));
        movingBlocks[3].setTexture(gTextures.orangeM2);

        movingBlocks[0].addButtonControl(1);
        movingBlocks[1].addButtonControl(2);
        movingBlocks[2].addButtonControl(3);
        movingBlocks[3].addLeverControl(4);

        keys.push_back(Key(Vector2f(512, 448), 1));
        keys.push_back(Key(Vector2f(832, 768), 2));

        setWinAreas(FloatRect(752, 80, 1, 32), FloatRect(784, 80, 1, 32));

        player1.setPos(Vector2f(64 * 1, 64 * 12)); //64, 64*12
        player2.setPos(Vector2f(64 * 22, 64 * 12)); //64*22, 64*12

        /*player1.setPos(Vector2f(64 * 4, 64 * 1));
        player2.setPos(Vector2f(64 * 4, 64 * 1));*/

    }
    else if (leveltype == 2) {
        int map2[14][24] =
        {
            {1,1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,1},
            {1,0,0,0,0,1,0,1,1,1,1,1,0,0,0,0,0,0,0,1,0,0,0,1},
            {1,0,1,1,1,1,0,0,0,0,1,0,0,0,0,0,0,1,1,1,0,1,1,1},
            {1,0,0,0,0,0,0,0,0,0,1,0,1,1,0,0,0,0,0,1,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,1,0,0,1,1,1,0,1},
            {1,1,1,1,1,1,0,1,1,1,1,0,0,0,0,0,1,1,1,1,0,0,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1},
            {1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1},
            {1,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,1,0,1},
            {1,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1},
            {1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        };
        for (int i = 0; i < 14; i++) {
            for (int j = 0; j < 24; j++) {
                if (map2[i][j] == 1) {
                    Block block(Vector2f(64 * j, 64 * i));
                    block.texture(gTextures.block);
                    blocks.push_back(block);
                }
            }
        }

        Saw saw1(Vector2f(800, 640), 96, 2);
        saw1.scale(1, 1);
        saw1.texturesaw(gTextures.saw);
        saws.push_back(saw1);
        Saw saw2(Vector2f(960, 160), 160, 1);
        saw2.scale(1, 1);
        saw2.texturesaw(gTextures.saw);
        saws.push_back(saw2);
        Saw saw3(Vector2f(1568, 224), 128, 1);
        saw3.scale(1, 1);
        saw3.texturesaw(gTextures.saw);
        saws.push_back(saw3);
        Saw saw4(Vector2f(1568, 480), 128, 1);
        saw4.scale(1, 1);
        saw4.texturesaw(gTextures.saw);
        saws.push_back(saw4);
        Saw saw5(Vector2f(736, 416), 0, 1);
        saw5.scale(1, 1);
        saw5.texturesaw(gTextures.saw);
        saws.push_back(saw5);
        Saw saw6(Vector2f(928, 416), 0, 1);
        saw6.scale(1, 1);
        saw6.texturesaw(gTextures.saw);
        saws.push_back(saw6);
        Saw saw7(Vector2f(288, 960), 0, 1);
        saw7.scale(1, 1);
        saw7.texturesaw(gTextures.saw);
        saws.push_back(saw7);

        pushableBlock pBlock1(Vector2f(384, -128));
        pBlock1.texture(gTextures.pushableBlock);
        pBlock1.scale(0.8, 0.8);
        pblocks.push_back(pBlock1);
        pushableBlock pBlock2(Vector2f(384, -256));
        pBlock2.texture(gTextures.pushableBlock);
        pBlock2.scale(0.8, 0.8);
        pblocks.push_back(pBlock2);
        pushableBlock pBlock3(Vector2f(512, -128));
        pBlock3.texture(gTextures.pushableBlock);
        pBlock3.scale(0.8, 0.8);
        pblocks.push_back(pBlock3);
        pushableBlock pBlock4(Vector2f(896, -128));
        pBlock4.texture(gTextures.pushableBlock);
        pBlock4.scale(0.8, 0.8);
        pblocks.push_back(pBlock4);

        buttons.push_back(Button(Vector2f(448, 816), Vector2f(64, 16), 3));
        buttons.push_back(Button(Vector2f(64, 432), Vector2f(64, 16), 5));
        buttons.push_back(Button(Vector2f(704, 816), Vector2f(64, 16), 7));
        buttons.push_back(Button(Vector2f(832, 816), Vector2f(64, 16), 7));

        levers.push_back(Lever(Vector2f(128, 768), Vector2f(64, 64), 1));
        levers.push_back(Lever(Vector2f(576, 384), Vector2f(64, 64), 2));
        levers.push_back(Lever(Vector2f(64, 512), Vector2f(64, 64), 4));
        levers.push_back(Lever(Vector2f(1152, 192), Vector2f(64, 64), 6));
        levers.push_back(Lever(Vector2f(1280, 320), Vector2f(64, 64), 8));

        movingBlocks.push_back(MovingBlock(Vector2f(384, -48), Vector2f(320, -48), Vector2f(64, 32), 100.0f, false, true, 1, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(384, -176), Vector2f(320, -176), Vector2f(64, 32), 100.0f, false, true, 2, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(176, 512), Vector2f(176, 448), Vector2f(64, 32), 100.0f, false, true, 3, 1));
        movingBlocks[2].setTexture(gTextures.blueM1);
        movingBlocks[2].setRotation(90);
        movingBlocks.push_back(MovingBlock(Vector2f(384, 448), Vector2f(320, 448), Vector2f(64, 32), 100.0f, true, true, 3, 1));
        movingBlocks[3].setTexture(gTextures.blueM1);
        movingBlocks.push_back(MovingBlock(Vector2f(512, -48), Vector2f(576, -48), Vector2f(64, 32), 100.0f, false, true, 4, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(448, 656), Vector2f(320, 656), Vector2f(128, 32), 100.0f, true, true, 5, 1));
        movingBlocks[5].setTexture(gTextures.purpleM2);
        movingBlocks.push_back(MovingBlock(Vector2f(896, -48), Vector2f(960, -48), Vector2f(64, 32), 100.0f, false, true, 6, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(1392, 768), Vector2f(1392, 832), Vector2f(64, 32), 100.0f, false, true, 7, 2));
        movingBlocks[7].setTexture(gTextures.yellowM1);
        movingBlocks[7].setRotation(90);
        movingBlocks.push_back(MovingBlock(Vector2f(1328, 64), Vector2f(1328, 0), Vector2f(64, 32), 100.0f, false, true, 8, 1));
        movingBlocks[8].setTexture(gTextures.greenM1);
        movingBlocks[8].setRotation(90);

        movingBlocks[0].addLeverControl(1);
        movingBlocks[1].addLeverControl(2);
        movingBlocks[2].addButtonControl(3);
        movingBlocks[3].addButtonControl(3);
        movingBlocks[4].addLeverControl(4);
        movingBlocks[5].addButtonControl(5);
        movingBlocks[6].addLeverControl(6);
        movingBlocks[7].addButtonControl(7);
        movingBlocks[8].addLeverControl(8);

        keys.push_back(Key(Vector2f(256, 192), 1));
        keys.push_back(Key(Vector2f(1408, 704), 2));

        setWinAreas(FloatRect(1456, 592, 1, 32), FloatRect(976, 528, 1, 32));

        player1.setPos(Vector2f(64 * 1, 64 * 12));
        player2.setPos(Vector2f(64 * 3, 64 * 7));
    }
    else if (leveltype == 3) {
        int map3[14][24] =
        {
            {1,1,0,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0,1,0,1,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,1,0,1,0,1},
            {1,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,1,1,1,1,1,1,1},
            {1,1,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,1},
            {1,0,0,0,0,1,1,1,1,0,0,1,0,1,1,1,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1},
            {1,0,0,0,0,0,0,1,0,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1},
            {1,1,1,1,0,0,0,1,0,1,0,0,0,0,1,0,0,0,0,0,0,1,0,1},
            {1,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,1,1,1,0,1},
            {1,0,0,0,0,1,0,1,1,1,1,1,1,1,0,1,0,0,0,0,0,1,0,1},
            {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
            {1,0,1,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1,0,0,1,0,1},
            {1,0,0,1,1,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1},
            {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        };
        for (int i = 0; i < 14; i++) {
            for (int j = 0; j < 24; j++) {
                if (map3[i][j] == 1) {
                    Block block(Vector2f(64 * j, 64 * i));
                    block.texture(gTextures.block);
                    blocks.push_back(block);
                }
            }
        }

        Saw saw1(Vector2f(544, 800), 128, 2);
        saw1.scale(1, 1);
        saw1.texturesaw(gTextures.saw);
        saws.push_back(saw1);
        Saw saw2(Vector2f(800, 800), 128, 2);
        saw2.scale(1, 1);
        saw2.texturesaw(gTextures.saw);
        saws.push_back(saw2);
        Saw saw3(Vector2f(928, 288), 192, 1);
        saw3.scale(1, 1);
        saw3.texturesaw(gTextures.saw);
        saws.push_back(saw3);

        pushableBlock pBlock1(Vector2f(384, 192));
        pBlock1.texture(gTextures.pushableBlock);
        pBlock1.scale(0.95, 0.95);
        pblocks.push_back(pBlock1);
        pushableBlock pBlock2(Vector2f(128, -128));
        pBlock2.setSpecial(true);
        pBlock2.texture(gTextures.pushableBlock);
        pBlock2.scale(0.8, 0.8);
        pblocks.push_back(pBlock2);
        pushableBlock pBlock3(Vector2f(448, -128));
        pBlock3.setSpecial(true);
        pBlock3.texture(gTextures.pushableBlock);
        pBlock3.scale(0.8, 0.8);
        pblocks.push_back(pBlock3);
        pushableBlock pBlock4(Vector2f(1088, 640));
        pBlock4.texture(gTextures.pushableBlock);
        pBlock4.scale(0.8, 0.8);
        pblocks.push_back(pBlock4);
        pushableBlock pBlock5(Vector2f(1152, -128));
        pBlock5.texture(gTextures.pushableBlock);
        pBlock5.scale(0.95, 0.95);
        pblocks.push_back(pBlock5);
        pushableBlock pBlock6(Vector2f(1280, -128));
        pBlock6.texture(gTextures.pushableBlock);
        pBlock6.scale(0.95, 0.95);
        pblocks.push_back(pBlock6);
        pushableBlock pBlock7(Vector2f(1408, -128));
        pBlock7.texture(gTextures.pushableBlock);
        pBlock7.scale(0.95, 0.95);
        pblocks.push_back(pBlock7);

        buttons.push_back(Button(Vector2f(128, 688), Vector2f(64, 16), 1));
        buttons.push_back(Button(Vector2f(64, 176), Vector2f(64, 16), 2));
        buttons.push_back(Button(Vector2f(448, 240), Vector2f(64, 16), 2));
        buttons.push_back(Button(Vector2f(256, 752), Vector2f(64, 16), 4));
        buttons.push_back(Button(Vector2f(512, 560), Vector2f(64, 16), 5));
        buttons.push_back(Button(Vector2f(704, 560), Vector2f(64, 16), 6));
        buttons.push_back(Button(Vector2f(1024, 816), Vector2f(64, 16), 7));
        buttons.push_back(Button(Vector2f(1280, 496), Vector2f(64, 16), 7));

        buttons.push_back(Button(Vector2f(1152, 112), Vector2f(64, 16), 13));
        buttons.push_back(Button(Vector2f(1280, 112), Vector2f(64, 16), 13));
        buttons.push_back(Button(Vector2f(1408, 112), Vector2f(64, 16), 13));

        levers.push_back(Lever(Vector2f(128, 768), Vector2f(64, 64), 3));

        levers.push_back(Lever(Vector2f(384, 768), Vector2f(64, 64), 10));
        levers.push_back(Lever(Vector2f(1024, 64), Vector2f(64, 64), 11));
        levers.push_back(Lever(Vector2f(1408, 768), Vector2f(64, 64), 12));

        movingBlocks.push_back(MovingBlock(Vector2f(192, 192), Vector2f(192, 448), Vector2f(64, 32), 100.0f, true, true, 1, 1));
        movingBlocks[0].setTexture(gTextures.redM1);
        movingBlocks.push_back(MovingBlock(Vector2f(64, 720), Vector2f(0, 720), Vector2f(64, 32), 100.0f, true, true, 2, 2));
        movingBlocks[1].setTexture(gTextures.pinkM1);
        movingBlocks.push_back(MovingBlock(Vector2f(128, -48), Vector2f(64, -48), Vector2f(64, 32), 100.0f, true, true, 3, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(448, -48), Vector2f(384, -48), Vector2f(64, 32), 100.0f, true, true, 4, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(960, 704), Vector2f(896, 704), Vector2f(64, 32), 100.0f, true, true, 5, 1));
        movingBlocks[4].setTexture(gTextures.blueM1);
        movingBlocks.push_back(MovingBlock(Vector2f(704, 64), Vector2f(640, 128), Vector2f(64, 32), 100.0f, false, true, 6, 1));
        movingBlocks[5].setTexture(gTextures.greenM1);
        movingBlocks.push_back(MovingBlock(Vector2f(1392, 768), Vector2f(1392, 832), Vector2f(64, 32), 100.0f, false, true, 7, 2));
        movingBlocks[6].setTexture(gTextures.orangeM1);
        movingBlocks[6].setRotation(90);

        movingBlocks.push_back(MovingBlock(Vector2f(1152, -48), Vector2f(1088, -48), Vector2f(64, 32), 100.0f, false, true, 10, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(1280, -48), Vector2f(1216, -48), Vector2f(64, 32), 100.0f, false, true, 11, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(1408, -48), Vector2f(1344, -48), Vector2f(64, 32), 100.0f, false, true, 12, 1));
        movingBlocks.push_back(MovingBlock(Vector2f(1408, 704), Vector2f(1536, 704), Vector2f(64, 32), 100.0f, false, true, 13, 3));
        movingBlocks[10].setTexture(gTextures.yellowM1);

        movingBlocks[0].addButtonControl(1);
        movingBlocks[1].addButtonControl(2);
        movingBlocks[2].addLeverControl(3);
        movingBlocks[3].addButtonControl(4);
        movingBlocks[4].addButtonControl(5);
        movingBlocks[5].addButtonControl(6);
        movingBlocks[6].addButtonControl(7);

        movingBlocks[7].addLeverControl(10);
        movingBlocks[8].addLeverControl(11);
        movingBlocks[9].addLeverControl(12);
        movingBlocks[10].addButtonControl(13);

        keys.push_back(Key(Vector2f(1408, 640), 1));

        setWinAreas(FloatRect(1344, 336, 1, 32), FloatRect(1344, 336, 1, 32));

        player1.setPos(Vector2f(64 * 1, 64 * 7));
        player2.setPos(Vector2f(64 * 2, 64 * 7));

        /*keys.push_back(Key(Vector2f(64*20, 64*5), 1));
        player1.setPos(Vector2f(64 * 18, 64 * 5));
        player2.setPos(Vector2f(64 * 19, 64 * 5));*/
    }
}

void gameLevel::isDead(float deltaTime) {
    bool p1Dead = false;
    bool p2Dead = false;

    for (auto& saw : saws) {
        if (VACHAM::saw(player1, saw) && !player1.getDead()) {
            p1Dead = true;
        }
        if (VACHAM::saw(player2, saw) && !player2.getDead()) {
            p2Dead = true;
        }
    }

    for (auto& spike : spikes) {
        if (player1.getBound().intersects(spike.getBounds()) && !player1.getDead()) {
            p1Dead = true;
        }
        if (player2.getBound().intersects(spike.getBounds()) && !player2.getDead()) {
            p2Dead = true;
        }
    }

    if (p1Dead) playerDeath(1);
    if (p2Dead) playerDeath(2);

    if ((player1.getDead() || player2.getDead()) && !GameOver) {
        deathTimer += deltaTime;

        if (deathTimer >= 2.0f) { // 2s
            GameOver = true;
            deathTimer = 0.0f;
        }
    }
}

void gameLevel::playerDeath(int playerNum) {
    if (playerNum == 1 && !player1.getDead()) {
        player1.setDead(true);
    }
    else if (playerNum == 2 && !player2.getDead()) {
        player2.setDead(true);
    }
}

//update lien tuc cho moi level
void gameLevel::updateLevel(float deltaTime, bool isPaused)
{
    if (isPaused) return;
    if (!GameOver && !levelCompleted) {
        player1.movement(blocks, pblocks);
        player2.movement(blocks, pblocks);

        //reset sau moi frame de tranh truong hop di tren khong hoac cham di 
        player1.setPushing(false);
        player2.setPushing(false);

        for (pushableBlock& block : pblocks) block.setOnGround(false);

        for (auto& button : buttons) {
            button.update(player1, player2, pblocks);
        }
        for (auto& lever : levers) {
            lever.update(player1, player2);
        }
        for (auto& movingBlock : movingBlocks) {
            movingBlock.update(deltaTime, buttons, levers);
        }

        FloatRect p1Bounds = player1.getBound();
        FloatRect p2Bounds = player2.getBound();

        for (auto& s : saws) s.updateMovement(deltaTime);
        for (auto& b : blocks) {
            if (VACHAM::touched(p1Bounds, b)) VACHAM::standing(player1, b);
            if (VACHAM::touched(p2Bounds, b)) VACHAM::standing(player2, b);
        }
        for (auto& pb : pblocks) {
            if (VACHAM::ptouched(p1Bounds, pb)) VACHAM::pstanding(player1, pb, blocks);
            if (VACHAM::ptouched(p2Bounds, pb)) VACHAM::pstanding(player2, pb, blocks);
            for (auto& b : blocks) {
                if (VACHAM::blockTouched(pb, b)) {
                    VACHAM::blockStanding(pb, b);
                }
            }
            for (auto& otherPb : pblocks) {
                if (&pb != &otherPb && VACHAM::pushableBlockTouched(pb, otherPb)) {
                    VACHAM::pushableBlockStanding(pb, otherPb);
                }
            }
        }

        for (auto& movingBlock : movingBlocks) {
            FloatRect blockBounds = movingBlock.getBounds();

            // Va cham Player vs MovingBlock
            if (p1Bounds.intersects(blockBounds)) {
                VACHAM::movingBlockStanding(player1, movingBlock);
            }
            if (p2Bounds.intersects(blockBounds)) {
                VACHAM::movingBlockStanding(player2, movingBlock);
            }

            // Va cham PushableBlock vs MovingBlock
            for (auto& pb : pblocks) {
                if (pb.getBound().intersects(blockBounds)) {
                    VACHAM::pushableMovingBlockStanding(pb, movingBlock);
                }
            }

            // Va cham MovingBlock vs Block thường
            for (auto& block : blocks) {
                if (blockBounds.intersects(block.ria())) {
                    VACHAM::movingBlockStaticStanding(movingBlock, block);
                }
            }
        }

        for (auto& movingBlock : movingBlocks) {
            if (movingBlock.getCarryPlayer()) {
                Vector2f platformSpeed = movingBlock.getSpeed();
                FloatRect platformBounds = movingBlock.getBounds();

                auto isOnBlock = [](FloatRect player, FloatRect block) {
                    float playerBottom = player.top + player.height;
                    float blockTop = block.top;
                    return player.intersects(block) &&
                        playerBottom >= blockTop - 5.0f &&
                        playerBottom <= blockTop + 15.0f;
                    };

                if (isOnBlock(player1.getBound(), platformBounds)) {
                    player1.setPos(player1.getPos() + platformSpeed * deltaTime);
                }
                if (isOnBlock(player2.getBound(), platformBounds)) {
                    player2.setPos(player2.getPos() + platformSpeed * deltaTime);
                    //cout << platformSpeed.x << " " << platformSpeed.y << endl;
                }
            }
        }

        isDead(deltaTime);
        player1.updatePlayer(deltaTime);
        player2.updatePlayer(deltaTime);
        for (auto& pblock : pblocks) pblock.update(deltaTime, 800.f);

        for (auto& key : keys) {
            key.update(player1, player2);
        }

        bool allKeysCollected = true;
        for (auto& key : keys) {
            if (!key.getCollected()) {
                allKeysCollected = false;
                break;
            }
        }

        isOnWin = (winArea1.intersects(player1.getBound()) && winArea2.intersects(player2.getBound()))
            || (winArea1.intersects(player2.getBound()) && winArea2.intersects(player1.getBound()));

        if (isOnWin && allKeysCollected) {
            gTextures.gameAudio.Door.play();
            levelCompleted = true;
        }
    }
    else {
        player1.updateAnimation(deltaTime);
        player2.updateAnimation(deltaTime);
    }

    if (leveltype == 1) {
        if (!buttons[0].getState()) {
            buttons[0].setTexture(gTextures.redB1);
        }
        else {
            buttons[0].setTexture(gTextures.redB2);
        }
        if (!buttons[1].getState()) {
            buttons[1].setTexture(gTextures.blueB1);
        }
        else {
            buttons[1].setTexture(gTextures.blueB2);
        }
        if (!buttons[2].getState()) {
            buttons[2].setTexture(gTextures.greenB1);
        }
        else {
            buttons[2].setTexture(gTextures.greenB2);
        }
        if (!buttons[3].getState()) {
            buttons[3].setTexture(gTextures.greenB1);
        }
        else {
            buttons[3].setTexture(gTextures.greenB2);
        }

        if (!levers[0].getState()) {
            levers[0].setTexture(gTextures.orangeL1);
        }
        else {
            levers[0].setTexture(gTextures.orangeL2);
        }
        //movingBlocks[0].setTexture(gTextures.redM2);
        //movingBlocks[0].setRotation(90.0f);
    }
    else if (leveltype == 2) {
        if (!buttons[0].getState()) {
            buttons[0].setTexture(gTextures.blueB1);
        }
        else {
            buttons[0].setTexture(gTextures.blueB2);
        }
        if (!buttons[1].getState()) {
            buttons[1].setTexture(gTextures.purpleB1);
        }
        else {
            buttons[1].setTexture(gTextures.purpleB2);
        }
        if (!buttons[2].getState()) {
            buttons[2].setTexture(gTextures.yellowB1);
        }
        else {
            buttons[2].setTexture(gTextures.yellowB2);
        }
        if (!buttons[3].getState()) {
            buttons[3].setTexture(gTextures.yellowB1);
        }
        else {
            buttons[3].setTexture(gTextures.yellowB2);
        }


        if (!levers[0].getState()) {
            levers[0].setTexture(gTextures.orangeL1);
        }
        else {
            levers[0].setTexture(gTextures.orangeL2);
        }
        if (!levers[1].getState()) {
            levers[1].setTexture(gTextures.orangeL1);
        }
        else {
            levers[1].setTexture(gTextures.orangeL2);
        }
        if (!levers[2].getState()) {
            levers[2].setTexture(gTextures.pinkL1);
        }
        else {
            levers[2].setTexture(gTextures.pinkL2);
        }
        if (!levers[3].getState()) {
            levers[3].setTexture(gTextures.redL1);
        }
        else {
            levers[3].setTexture(gTextures.redL2);
        }
        if (!levers[4].getState()) {
            levers[4].setTexture(gTextures.greenL1);
        }
        else {
            levers[4].setTexture(gTextures.greenL2);
        }
    }
    else {
        if (!buttons[0].getState()) {
            buttons[0].setTexture(gTextures.redB1);
        }
        else {
            buttons[0].setTexture(gTextures.redB2);
        }
        if (!buttons[1].getState()) {
            buttons[1].setTexture(gTextures.pinkB1);
        }
        else {
            buttons[1].setTexture(gTextures.pinkB2);
        }
        if (!buttons[2].getState()) {
            buttons[2].setTexture(gTextures.pinkB1);
        }
        else {
            buttons[2].setTexture(gTextures.pinkB2);
        }
        if (!buttons[3].getState()) {
            buttons[3].setTexture(gTextures.purpleB1);
        }
        else {
            buttons[3].setTexture(gTextures.purpleB2);
        }
        if (!buttons[4].getState()) {
            buttons[4].setTexture(gTextures.blueB1);
        }
        else {
            buttons[4].setTexture(gTextures.blueB2);
        }
        if (!buttons[5].getState()) {
            buttons[5].setTexture(gTextures.greenB1);
        }
        else {
            buttons[5].setTexture(gTextures.greenB2);
        }
        if (!buttons[6].getState()) {
            buttons[6].setTexture(gTextures.orangeB1);
        }
        else {
            buttons[6].setTexture(gTextures.orangeB2);
        }
        if (!buttons[7].getState()) {
            buttons[7].setTexture(gTextures.orangeB1);
        }
        else {
            buttons[7].setTexture(gTextures.orangeB2);
        }
        if (!buttons[8].getState()) {
            buttons[8].setTexture(gTextures.yellowB1);
        }
        else {
            buttons[8].setTexture(gTextures.yellowB2);
        }
        if (!buttons[9].getState()) {
            buttons[9].setTexture(gTextures.yellowB1);
        }
        else {
            buttons[9].setTexture(gTextures.yellowB2);
        }
        if (!buttons[10].getState()) {
            buttons[10].setTexture(gTextures.yellowB1);
        }
        else {
            buttons[10].setTexture(gTextures.yellowB2);
        }


        if (!levers[0].getState()) {
            levers[0].setTexture(gTextures.yellowL1);
        }
        else {
            levers[0].setTexture(gTextures.yellowL2);
        }
        if (!levers[1].getState()) {
            levers[1].setTexture(gTextures.yellowL1);
        }
        else {
            levers[1].setTexture(gTextures.yellowL2);
        }
        if (!levers[2].getState()) {
            levers[2].setTexture(gTextures.yellowL1);
        }
        else {
            levers[2].setTexture(gTextures.yellowL2);
        }
        if (!levers[3].getState()) {
            levers[3].setTexture(gTextures.yellowL1);
        }
        else {
            levers[3].setTexture(gTextures.yellowL2);
        }
    }
}

void gameLevel::drawLevel(RenderWindow& window) {
    for (auto& b : blocks) b.drawBlock(window);
    for (auto& s : saws) s.drawsaw(window);
    for (auto& sp : spikes) sp.drawspike(window);
    for (auto& pb : pblocks) pb.drawPBlock(window);

    for (auto& button : buttons) button.draw(window);
    for (auto& lever : levers) lever.draw(window);
    for (auto& movingBlock : movingBlocks) movingBlock.draw(window);

    for (auto& key : keys) key.draw(window);

    player1.draw(window);
    player2.draw(window);
    if (GameOver || isPaused || levelCompleted) {
        drawPauseScreen(window);
    }
}

//AI lam xau qua the, Duc xu ly ho nhe
void gameLevel::drawPauseScreen(RenderWindow& window) {
    RectangleShape overlay(Vector2f(window.getSize().x, window.getSize().y));
    overlay.setFillColor(Color(0, 0, 0, 150));
    window.draw(overlay);

    Font font;
    font = gTextures.fontKarmaFuture;
    if (levelCompleted) {
        Text winText;
        winText.setFont(font);
        winText.setString("LEVEL COMPLETED!");
        winText.setCharacterSize(110);
        winText.setOutlineColor(Color::White);
        winText.setOutlineThickness(8);
        winText.setFillColor(Color(45, 134, 89));
        winText.setPosition(window.getSize().x / 2 - 500, window.getSize().y / 2 - 160);
        window.draw(winText);

        Text keyText;
        keyText.setFont(font);
        keyText.setString("Congratulation!!");
        keyText.setCharacterSize(40);
        keyText.setFillColor(Color::White);
        keyText.setOutlineColor(Color(0, 26, 51));
        keyText.setOutlineThickness(3);
        keyText.setPosition(window.getSize().x / 2 - 150, window.getSize().y / 2);
        window.draw(keyText);
    }
    else if (GameOver) {
        Text gameOverText;
        gameOverText.setFont(font);
        gameOverText.setString("GAME OVER");
        gameOverText.setCharacterSize(150);
        gameOverText.setFillColor(Color::Red);
        gameOverText.setOutlineColor(Color::White);
        gameOverText.setOutlineThickness(15);
        gameOverText.setPosition(window.getSize().x / 2 - 400, window.getSize().y / 2 - 200);
        window.draw(gameOverText);

        Text loseText;
        loseText.setFont(font);
        loseText.setString("Both players failed!");
        loseText.setCharacterSize(40);
        loseText.setFillColor(Color::White);
        loseText.setOutlineColor(Color(0, 26, 51));
        loseText.setOutlineThickness(3);
        loseText.setPosition(window.getSize().x / 2 - 195, window.getSize().y / 2);
        window.draw(loseText);
    }
    else {
        Text pauseText;
        pauseText.setFont(font);
        pauseText.setString("PAUSED");
        pauseText.setCharacterSize(150);
        pauseText.setFillColor(Color(218, 165, 32));
        pauseText.setOutlineColor(Color:: White);
        pauseText.setOutlineThickness(15);
        pauseText.setPosition(window.getSize().x / 2 - 280, window.getSize().y / 2 - 200);
        window.draw(pauseText);
        
    }

    Sprite restartBut, escBut, continueBut;
    Texture restartTex, escTex, continueTex;
    restartTex = gTextures.buttonRestart;
    restartBut.setTexture(restartTex);
    restartBut.setOrigin(restartBut.getLocalBounds().width / 2, restartBut.getLocalBounds().height / 2);
    restartBut.setPosition(window.getSize().x / 2 - 135 - 10, window.getSize().y / 2 + 85 + 20);
    restartBut.setScale(2.5, 2.5);
    escTex = gTextures.buttonEsc;
    escBut.setTexture(escTex);
    escBut.setOrigin(escBut.getLocalBounds().width / 2, escBut.getLocalBounds().height / 2);
    escBut.setPosition(window.getSize().x / 2 - 165 - 10, window.getSize().y / 2 + 135 + 20);
    escBut.setScale(3.2, 3.2);
    continueTex = gTextures.buttonPlay;
    continueBut.setTexture(continueTex);
    continueBut.setOrigin(continueBut.getLocalBounds().width / 2, continueBut.getLocalBounds().height / 2);
    continueBut.setPosition(window.getSize().x / 2 - 155 - 10, window.getSize().y / 2 + 185 + 20);
    continueBut.setScale(2.5, 2.5);

    Text restartText;
    restartText.setFont(font);
    restartText.setString("Press R to restart");
    restartText.setCharacterSize(30);
    restartText.setFillColor(Color::Green);
    restartText.setOutlineColor(Color(0, 26, 51));
    restartText.setOutlineThickness(3);
    restartText.setPosition(window.getSize().x / 2 - 100 - 10, window.getSize().y / 2 + 70 + 20);
    window.draw(restartText);
    window.draw(restartBut);

    Text menuText;
    menuText.setFont(font);
    menuText.setString("Press ESC to main menu");
    menuText.setCharacterSize(30);
    menuText.setFillColor(Color::Cyan);
    menuText.setOutlineColor(Color(0, 26, 51));
    menuText.setOutlineThickness(3);
    menuText.setPosition(window.getSize().x / 2 - 130 - 10, window.getSize().y / 2 + 120 + 20);
    window.draw(menuText);
    window.draw(escBut);

    if (!GameOver && !getLevelCompleted()) {
        Text continueText;
        continueText.setFont(font);
        continueText.setString("Press C to continue");
        continueText.setCharacterSize(30);
        continueText.setFillColor(Color::White);
        continueText.setOutlineColor(Color(0, 26, 51));
        continueText.setOutlineThickness(3);
        continueText.setPosition(window.getSize().x / 2 - 120 - 10, window.getSize().y / 2 + 170 + 20);
        window.draw(continueText);
        window.draw(continueBut);
    }
}