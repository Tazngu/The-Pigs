#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
using namespace sf;
struct PlayerAnimation {
    Texture* texture;     // tro toi spritesheet
    int frameWidth;           
    int frameHeight;           
    int totalFrames;          
    float animationSpeed;     
    bool reversed;            //duyet nguoc hay xuoi

    PlayerAnimation();
    void setup(Texture* tex, int frames, float speed, bool rev = false);
    IntRect getFrame(int frameNumber, bool facingRight) const;
};

struct PlayerAniData {
    Texture player1_idle;
    Texture player1_run;
    Texture player1_jump;
    Texture player1_death;
    Texture player2_idle;
    Texture player2_run;
    Texture player2_jump;
    Texture player2_death;
};

struct GameAudio {
    SoundBuffer MenuBG;
    SoundBuffer GameBG;
    SoundBuffer death;
    SoundBuffer steps;
    SoundBuffer keycollect;
    SoundBuffer door;
    SoundBuffer button;
    SoundBuffer lever;

    Sound MenuBGsound;
    Sound GameBGsound;
    Sound deathsound;
    Sound Steps;
    Sound keyCollect;
    Sound Door;
    Sound Button;
    Sound Lever;

    void setVolume(int scale) {
        int volume = scale * 10;
        MenuBGsound.setVolume(volume);
        GameBGsound.setVolume(volume);
        deathsound.setVolume(volume);
        Steps.setVolume(volume);
        keyCollect.setVolume(volume);
        Door.setVolume(volume);
        Button.setVolume(volume);
        Lever.setVolume(volume);
    }
};


struct GameTextures {
    GameAudio gameAudio;

    // Background
    Texture menuBackground;
    Texture selectLevebg;
    Texture lv1Background;
    Texture lv2Background;
    Texture lv3Background;
    Texture creditbg;
    Texture htpbg;

    // Buttons
    Texture buttonPlay;
    Texture buttonVolume;
    Texture buttonSettings;
    Texture buttonLeaderboard;
    Texture buttonClose;
    Texture buttonMute;
    Texture buttonRestart;
    Texture buttonEsc;

    // Game objects
    Texture block;
    Texture pushableBlock;
    Texture saw;
    Texture elevator;
    Texture spike;

    Texture key;

    Texture blueB1;
    Texture greenB1;
    Texture orangeB1;
    Texture pinkB1;
    Texture purpleB1;
    Texture redB1;
    Texture yellowB1;
    Texture blueB2;
    Texture greenB2;
    Texture orangeB2;
    Texture pinkB2;
    Texture purpleB2;
    Texture redB2;
    Texture yellowB2;

    Texture blueL1;
    Texture greenL1;
    Texture orangeL1;
    Texture pinkL1;
    Texture purpleL1;
    Texture redL1;
    Texture yellowL1;
    Texture blueL2;
    Texture greenL2;
    Texture orangeL2;
    Texture pinkL2;
    Texture purpleL2;
    Texture redL2;
    Texture yellowL2;

    Texture blueM1;
    Texture greenM1;
    Texture orangeM1;
    Texture pinkM1;
    Texture purpleM1;
    Texture redM1;
    Texture yellowM1;
    Texture blueM2;
    Texture greenM2;
    Texture orangeM2;
    Texture pinkM2;
    Texture purpleM2;
    Texture redM2;
    Texture yellowM2;

    // Player Animations
    PlayerAniData playerAnis;

    // Fonts
    Font fontKarmaFuture;

    void loadAll();
};

extern GameTextures gTextures; //bien toan cuc de truy cap duoc o moi vi tri trong main