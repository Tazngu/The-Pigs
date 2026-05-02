#include "GameTextures.h"
GameTextures gTextures;
PlayerAnimation::PlayerAnimation() : texture(nullptr), frameWidth(0), frameHeight(0), totalFrames(0), animationSpeed(0.1f), reversed(false) {}

void PlayerAnimation::setup(Texture* tex, int frames, float speed, bool rev) {
    texture = tex;
    totalFrames = frames;
    animationSpeed = speed;
    reversed = rev;

    if (texture && totalFrames > 0) {
        frameWidth = texture->getSize().x / totalFrames;
        frameHeight = texture->getSize().y / 2;
    }
}

IntRect PlayerAnimation::getFrame(int frameNumber, bool facingRight) const {
    int currentFrame;
    if (reversed) {
        currentFrame = totalFrames - 1 - frameNumber;
    }
    else {
        currentFrame = frameNumber;
    }

    int direction;
    if (facingRight) {
        direction = 0; 
    }
    else {
        direction = 1; 
    }
    return IntRect(currentFrame * frameWidth, direction * frameHeight, frameWidth, frameHeight);
}

void GameTextures::loadAll() {
    // Load background
    menuBackground.loadFromFile("../../data/Images/Background/green_bg.png");
    selectLevebg.loadFromFile("../../data/Images/Background/selectLevelbg.png");
    lv1Background.loadFromFile("../../data/Images/Background/backgroundLevel1.png");
    lv2Background.loadFromFile("../../data/Images/Background/backgroundLevel2.png");
    lv3Background.loadFromFile("../../data/Images/Background/backgroundLevel3.png");
    creditbg.loadFromFile("../../data/Images/Background/creditBG.png");
    htpbg.loadFromFile("../../data/Images/Background/htpBG.png");

    // Load buttons
    buttonPlay.loadFromFile("../../data/Images/Buttons/Play.png");
    buttonVolume.loadFromFile("../../data/Images/Buttons/Volume.png");
    buttonSettings.loadFromFile("../../data/Images/Buttons/Settings.png");
    buttonLeaderboard.loadFromFile("../../data/Images/Buttons/Leaderboard.png");
    buttonClose.loadFromFile("../../data/Images/Buttons/Close.png");
    buttonMute.loadFromFile("../../data/Images/Buttons/Mute.png");
    buttonRestart.loadFromFile("../../data/Images/Buttons/Restart.png");
    buttonEsc.loadFromFile("../../data/Images/Buttons/Back.png");

    // Load ingame objects
    block.loadFromFile("../../data/Images/Objects/Block.png");
    pushableBlock.loadFromFile("../../data/Images/Objects/blockPushable.png");
    saw.loadFromFile("../../data/Images/Objects/saw.png");
    elevator.loadFromFile("../../data/Images/Buttons/Close.png");
    spike.loadFromFile("../../data/Images/Objects/spikes.png");

    key.loadFromFile("../../data/Images/Objects/key.png");

    blueB1.loadFromFile("../../data/Images/Objects/Button/blueButton1.png");
    blueB2.loadFromFile("../../data/Images/Objects/Button/blueButton2.png");
    greenB1.loadFromFile("../../data/Images/Objects/Button/greenButton1.png");
    greenB2.loadFromFile("../../data/Images/Objects/Button/greenButton2.png");
    orangeB1.loadFromFile("../../data/Images/Objects/Button/orangeButton1.png");
    orangeB2.loadFromFile("../../data/Images/Objects/Button/orangeButton2.png");
    pinkB1.loadFromFile("../../data/Images/Objects/Button/pinkButton1.png");
    pinkB2.loadFromFile("../../data/Images/Objects/Button/pinkButton2.png");
    purpleB1.loadFromFile("../../data/Images/Objects/Button/purpleButton1.png");
    purpleB2.loadFromFile("../../data/Images/Objects/Button/purpleButton2.png");
    redB1.loadFromFile("../../data/Images/Objects/Button/redButton1.png");
    redB2.loadFromFile("../../data/Images/Objects/Button/redButton2.png");
    yellowB1.loadFromFile("../../data/Images/Objects/Button/yellowButton1.png");
    yellowB2.loadFromFile("../../data/Images/Objects/Button/yellowButton2.png");

    blueL1.loadFromFile("../../data/Images/Objects/Lever/blueLever1.png");
    blueL2.loadFromFile("../../data/Images/Objects/Lever/blueLever2.png");
    greenL1.loadFromFile("../../data/Images/Objects/Lever/greenLever1.png");
    greenL2.loadFromFile("../../data/Images/Objects/Lever/greenLever2.png");
    orangeL1.loadFromFile("../../data/Images/Objects/Lever/orangeLever1.png");
    orangeL2.loadFromFile("../../data/Images/Objects/Lever/orangeLever2.png");
    pinkL1.loadFromFile("../../data/Images/Objects/Lever/pinkLever1.png");
    pinkL2.loadFromFile("../../data/Images/Objects/Lever/pinkLever2.png");
    purpleL1.loadFromFile("../../data/Images/Objects/Lever/purpleLever1.png");
    purpleL2.loadFromFile("../../data/Images/Objects/Lever/purpleLever2.png");
    redL1.loadFromFile("../../data/Images/Objects/Lever/redLever1.png");
    redL2.loadFromFile("../../data/Images/Objects/Lever/redLever2.png");
    yellowL1.loadFromFile("../../data/Images/Objects/Lever/yellowLever1.png");
    yellowL2.loadFromFile("../../data/Images/Objects/Lever/yellowLever2.png");

    blueM1.loadFromFile("../../data/Images/Objects/Elevator/blueElevator1block.png");
    blueM2.loadFromFile("../../data/Images/Objects/Elevator/blueElevator2block.png");
    greenM1.loadFromFile("../../data/Images/Objects/Elevator/greenElevator1block.png");
    greenM2.loadFromFile("../../data/Images/Objects/Elevator/greenElevator2block.png");
    orangeM1.loadFromFile("../../data/Images/Objects/Elevator/orangeElevator1block.png");
    orangeM2.loadFromFile("../../data/Images/Objects/Elevator/orangeElevator2block.png");
    pinkM1.loadFromFile("../../data/Images/Objects/Elevator/pinkElevator1block.png");
    pinkM2.loadFromFile("../../data/Images/Objects/Elevator/pinkElevator2block.png");
    purpleM1.loadFromFile("../../data/Images/Objects/Elevator/purpleElevator1block.png");
    purpleM2.loadFromFile("../../data/Images/Objects/Elevator/purpleElevator2block.png");
    redM1.loadFromFile("../../data/Images/Objects/Elevator/redElevator1block.png");
    redM2.loadFromFile("../../data/Images/Objects/Elevator/redElevator2block.png");
    yellowM1.loadFromFile("../../data/Images/Objects/Elevator/yellowElevator1block.png");
    yellowM2.loadFromFile("../../data/Images/Objects/Elevator/yellowElevator2block.png");

    // Load player spritesheets
    playerAnis.player1_idle.loadFromFile("../../data/SpriteSheet/MrPig(24x21)/mrpigIdle.png");
    playerAnis.player1_run.loadFromFile("../../data/SpriteSheet/MrPig(24x21)/mrpigRun.png");
    playerAnis.player1_jump.loadFromFile("../../data/SpriteSheet/MrPig(24x21)/mrpigJump.png");
    playerAnis.player1_death.loadFromFile("../../data/SpriteSheet/MrPig(24x21)/mrpigDead.png");

    playerAnis.player2_idle.loadFromFile("../../data/SpriteSheet/MrsPig(28x24)/mrspigIdle.png");
    playerAnis.player2_run.loadFromFile("../../data/SpriteSheet/MrsPig(28x24)/mrspigRun.png");
    playerAnis.player2_jump.loadFromFile("../../data/SpriteSheet/MrsPig(28x24)/mrspigJump.png");
    playerAnis.player2_death.loadFromFile("../../data/SpriteSheet/MrsPig(28x24)/mrspigDead.png");

    // Load fonts
    fontKarmaFuture.loadFromFile("../../data/Fonts/KarmaFuture.ttf");

    // Load audio
    gameAudio.MenuBG.loadFromFile("../../data/Audio/Menu Audio.mp3");
    gameAudio.GameBG.loadFromFile("../../data/Audio/Gameplay Audio.mp3");
    gameAudio.death.loadFromFile("../../data/Audio/dead.mp3");
    gameAudio.door.loadFromFile("../../data/Audio/door.mp3");
    gameAudio.keycollect.loadFromFile("../../data/Audio/key_collect.mp3");
    gameAudio.steps.loadFromFile("../../data/Audio/pig_steps.mp3");
    gameAudio.button.loadFromFile("../../data/Audio/button.mp3");
    gameAudio.lever.loadFromFile("../../data/Audio/lever.mp3");

    // Load audio buffers
    gameAudio.MenuBGsound.setBuffer(gameAudio.MenuBG);
    gameAudio.GameBGsound.setBuffer(gameAudio.GameBG);
    gameAudio.deathsound.setBuffer(gameAudio.death);
    gameAudio.Steps.setBuffer(gameAudio.steps);
    gameAudio.keyCollect.setBuffer(gameAudio.keycollect);
    gameAudio.Door.setBuffer(gameAudio.door);
    gameAudio.Button.setBuffer(gameAudio.button);
    gameAudio.Lever.setBuffer(gameAudio.lever);

}