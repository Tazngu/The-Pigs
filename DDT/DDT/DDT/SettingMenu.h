#pragma once
#include<SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;
class SettingMenu {
private:
	int SettingOption;
	Font font;
	int audioScale;
	Text volume;
	RectangleShape volumeBars[10];

public:
	Text SettingOptions[3];
	Sprite audioButtons[3];
	Texture audioTexture[3];
	SettingMenu(float screenWidth, float screenHeight);
	void settingdraw(RenderWindow& Window);
	void settingUp();
	void settingDown();
	void settingselect(int k);
	void tanggiam(Keyboard::Key key);
	void updateVisual();
	int getOption() {
		return SettingOption;
	}
	int getAudioScale() {
		return audioScale;
	}
	void resetOption() {
		SettingOptions[SettingOption].setCharacterSize(40);
		SettingOption = 0;
		SettingOptions[SettingOption].setCharacterSize(50);
	}
	~SettingMenu();
};