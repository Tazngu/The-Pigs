#include "SettingMenu.h"
#include "gameTextures.h"

SettingMenu::SettingMenu(float screenWidth, float screenHeight)
{
	font = gTextures.fontKarmaFuture;
	SettingOption = 0;
	audioScale = 5;
	float centerX = screenWidth / 2.5;
	float startY = screenHeight / 4;
	float spacing = screenHeight / 6;
	
	audioTexture[0] = gTextures.buttonVolume;
	audioTexture[1] = gTextures.buttonMute;
	audioTexture[2] = gTextures.buttonClose;

	//SetupSettingMenu
	for (int i = 0; i < 3; i++) {
		SettingOptions[i].setFont(font);
		SettingOptions[i].setFillColor(Color(0, 0, 0));
		SettingOptions[i].setOutlineColor(Color::White);
		SettingOptions[i].setOutlineThickness(5);
		SettingOptions[i].setCharacterSize(40);
		SettingOptions[i].setOrigin(SettingOptions[i].getLocalBounds().width / 2, SettingOptions[i].getLocalBounds().height / 2);
		SettingOptions[i].setPosition(centerX, startY + (i * spacing));

		audioButtons[i].setTexture(audioTexture[i]);
		audioButtons[i].setOrigin(audioButtons[i].getLocalBounds().width / 2, audioButtons[i].getLocalBounds().height / 2);
		audioButtons[i].setPosition(centerX - 60, startY + (i * spacing) + 30);
		if (i != 2) { audioButtons[i].setScale(3.5, 3.5); }
		else audioButtons[i].setScale(4.5, 4.5);
	}

	SettingOptions[0].setString("Audio Scale");
	SettingOptions[1].setString("Mute");
	SettingOptions[2].setString("Return");
	SettingOptions[SettingOption].setCharacterSize(50);

	float barX = centerX + SettingOptions[0].getGlobalBounds().width + 40;
	for (int i = 0; i < 10; i++) {
		volumeBars[i].setSize(Vector2f(15.0, 35.0));
		volumeBars[i].setPosition(barX + (20 * i), startY + 15);
		volumeBars[i].setFillColor(Color(100, 100, 100));
	}
	updateVisual();
}

void SettingMenu::settingdraw(RenderWindow& Window){
	for (int i = 0; i < 3; i++) {
		Window.draw(SettingOptions[i]);
		Window.draw(audioButtons[i]);
	}
	for (int i = 0; i < 10; i++) Window.draw(volumeBars[i]);
}

void SettingMenu::settingUp(){
	if (SettingOption >= 0) {
		SettingOptions[SettingOption].setCharacterSize(40);
		SettingOption--;
		if (SettingOption == -1) SettingOption = 2;
		SettingOptions[SettingOption].setCharacterSize(50);
	}
}

void SettingMenu::settingDown()
{
	if (SettingOption <= 2) {
		SettingOptions[SettingOption].setCharacterSize(40);
		SettingOption++;
		if (SettingOption == 3) SettingOption = 0;
		SettingOptions[SettingOption].setCharacterSize(50);
	}
}

void SettingMenu::settingselect(int k)
{
	SettingOption = k;
}

void SettingMenu::tanggiam(Keyboard::Key key){
	if (SettingOption == 0) { 
		if (key == Keyboard::Left || key == Keyboard::A) {
			if (audioScale >= 1) audioScale -= 1;
			updateVisual();
		}
		else if (key == Keyboard::Right || key == Keyboard::D) {
			if (audioScale <= 9) audioScale += 1;
			updateVisual();
		}
	}
	if (SettingOption == 1) {
		if (key == Keyboard::Enter) {
			audioScale = 0;
			updateVisual();
		}
	}
}

void SettingMenu::updateVisual(){
	for (int i = 0; i < 10; i++) {
		if (i < audioScale) {
			volumeBars[i].setFillColor(Color::White);
		}
		else {
			volumeBars[i].setFillColor(Color(100, 100, 100, 150)); 
		}
	}
}

SettingMenu::~SettingMenu(){}
