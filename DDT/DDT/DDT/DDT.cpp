#include<SFML/Graphics.hpp>
#include<iostream>
#include"Menu.h"
#include"playerMovement.h"
#include"SettingMenu.h"
#include"dangers.h"
#include"Block.h"
#include"levelMenu.h"
#include"levels.h"
#include"gameTextures.h"
#include"credit.h"
#include"howtoplay.h"
enum class gameState {
    MAIN_MENU,
    AUDIO,
    PLAYING,
    LEVELS,
    CREDITS,
    HOWTOPLAY,
    EXIT
};
gameState currentState = gameState::MAIN_MENU;
using namespace std;
using namespace sf;
const int screenHeight = 896; //14*64
const int screenWidth = 1536; //24*64

int main() {
	RenderWindow Window(VideoMode(screenWidth, screenHeight), "3 Piggy");
    gTextures.loadAll();
    Sprite menuBG, menuCredit, menuHTP;
    menuBG.setTexture(gTextures.menuBackground);
    menuCredit.setTexture(gTextures.creditbg);
    menuHTP.setTexture(gTextures.htpbg);
    Sprite selectLevelbg;
    selectLevelbg.setTexture(gTextures.selectLevebg);
    Sprite lv1BG;
    lv1BG.setTexture(gTextures.lv1Background);
    Sprite lv2BG;
    lv2BG.setTexture(gTextures.lv2Background);
    Sprite lv3BG;
    lv3BG.setTexture(gTextures.lv3Background);
	Menu mainMenu(screenWidth, screenHeight);
    SettingMenu AudioMenu(screenWidth,screenHeight);
    levelMenu LevelMenu(screenWidth, screenHeight);
    creditMenu CreditMenu(screenWidth, screenHeight);
    howtoplay HTPmenu(screenWidth, screenHeight);
    gameLevel GameLevel(1);
    Clock clock;
    int audioScale;
    bool levelSelected = false;
    while (Window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        Event event;
        while (Window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                Window.close();
            }

            if (event.type == Event::KeyPressed) {
                switch (currentState) {
                case gameState::MAIN_MENU:
                    if (event.key.code == Keyboard::Up || event.key.code == Keyboard::W) {
                        mainMenu.Up();
                    }
                    else if (event.key.code == Keyboard::Down || event.key.code == Keyboard::S) {
                        mainMenu.Down();
                    }
                    else if (event.key.code == Keyboard::Enter) {
                        int selectOption = mainMenu.getSelected();
                        if (selectOption == 0) currentState = gameState::LEVELS;
                        else if (selectOption == 1) currentState = gameState::AUDIO;
                        else if (selectOption == 2) currentState = gameState::CREDITS;
                        else if (selectOption == 3) currentState = gameState::HOWTOPLAY;
                        else currentState = gameState::EXIT;
                    }
                    break;

                case gameState::AUDIO:
                    if (event.key.code == Keyboard::Escape || (event.key.code == Keyboard::Enter && AudioMenu.getOption() == 2)) {
                        AudioMenu.resetOption();
                        currentState = gameState::MAIN_MENU;
                    }
                    else if (event.key.code == Keyboard::Up || event.key.code == Keyboard::W) AudioMenu.settingUp();
                    else if (event.key.code == Keyboard::Down || event.key.code == Keyboard::S) AudioMenu.settingDown();
                    else {
                        AudioMenu.tanggiam(event.key.code);
                    }
                    audioScale = AudioMenu.getAudioScale();
                    gTextures.gameAudio.setVolume(audioScale);
                    break;
                case gameState::CREDITS:
                    if (event.key.code == Keyboard::Escape) {
                        currentState = gameState::MAIN_MENU;
                    }
                    break;
                case gameState::HOWTOPLAY:
                    if (event.key.code == Keyboard::Escape) {
                        currentState = gameState::MAIN_MENU;
                    }
                case gameState::LEVELS:
                    if (event.key.code == Keyboard::Left || event.key.code == Keyboard::A) LevelMenu.levelUp();
                    else if (event.key.code == Keyboard::Right || event.key.code == Keyboard::D) LevelMenu.levelDown();
                    else if (event.key.code == Keyboard::Escape) {
                        LevelMenu.reset();
                        currentState = gameState::MAIN_MENU;
                    }
                    else if (event.key.code == Keyboard::Enter) {
                        int selected = LevelMenu.getSelected();
                            GameLevel.load(selected + 1);
                            levelSelected = true;
                            GameLevel.isPaused = false;
                            currentState = gameState::PLAYING;
                    }
                    break;

                case gameState::PLAYING:
                    if (event.key.code == Keyboard::Escape) {
                        if (!GameLevel.GameOver) {
                            if (!GameLevel.isPaused && !GameLevel.getLevelCompleted()) {
                                GameLevel.isPaused = true;
                            }
                            else {
                                GameLevel.GameOver = false;
                                GameLevel.setLevelCompleted(false);
                                GameLevel.resetPlayers();
                                GameLevel.isPaused = false;
                                currentState = gameState::MAIN_MENU;
                            }
                        }
                        else {
                            currentState = gameState::MAIN_MENU;
                        }
                    }
                    if (GameLevel.GameOver || GameLevel.isPaused || GameLevel.getLevelCompleted()) {
                        if (event.key.code == Keyboard::R) {
                            GameLevel.resetLevel();
                            GameLevel.isPaused = false;
                        }
                        else if (event.key.code == Keyboard::C && GameLevel.isPaused) {
                            GameLevel.isPaused = false;
                        }
                    }
                    break;
                }
            }
        }
        Window.clear();
        switch (currentState) {
        case gameState::MAIN_MENU:
            if (gTextures.gameAudio.MenuBGsound.getStatus() != Sound::Playing) {
                gTextures.gameAudio.MenuBGsound.play();
                gTextures.gameAudio.GameBGsound.stop();
            }
            Window.draw(menuBG);
            mainMenu.draw(Window);
            break;

        case gameState::AUDIO:
            if (gTextures.gameAudio.MenuBGsound.getStatus() != Sound::Playing) {
                gTextures.gameAudio.MenuBGsound.play();
                gTextures.gameAudio.GameBGsound.stop();
            }
            Window.draw(menuBG);
            AudioMenu.settingdraw(Window);
            break;
        case gameState::CREDITS:
            if (gTextures.gameAudio.MenuBGsound.getStatus() != Sound::Playing) {
                gTextures.gameAudio.MenuBGsound.play();
                gTextures.gameAudio.GameBGsound.stop();
            }
            Window.draw(menuCredit);
            CreditMenu.creditdraw(Window);
            break;
        case gameState::HOWTOPLAY:
            if (gTextures.gameAudio.MenuBGsound.getStatus() != Sound::Playing) {
                gTextures.gameAudio.MenuBGsound.play();
                gTextures.gameAudio.GameBGsound.stop();
            }
            Window.draw(menuHTP);
            HTPmenu.HTPdraw(Window);
            break;
        case gameState::LEVELS:
            if (gTextures.gameAudio.MenuBGsound.getStatus() != Sound::Playing) {
                gTextures.gameAudio.MenuBGsound.play();
                gTextures.gameAudio.GameBGsound.stop();
            }
            Window.draw(selectLevelbg);
            LevelMenu.draw(Window);
            break;

        case gameState::PLAYING:
            if (gTextures.gameAudio.GameBGsound.getStatus() != Sound::Playing) {
                gTextures.gameAudio.GameBGsound.play();
                gTextures.gameAudio.MenuBGsound.stop();
            }
            if (levelSelected == true) {
                int lv = LevelMenu.getSelected();
                if (lv == 0) Window.draw(lv1BG);
                else if (lv == 1) Window.draw(lv2BG);
                else if (lv == 2) Window.draw(lv3BG);
                GameLevel.updateLevel(deltaTime, GameLevel.isPaused);
                GameLevel.drawLevel(Window);
            }
            break;
        case gameState::EXIT:
            Window.close();
        }
        Window.display();
    }
}
