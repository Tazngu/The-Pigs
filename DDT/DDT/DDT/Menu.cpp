#include "Menu.h"
#include"gameTextures.h"
//Main menu

Menu::Menu(float screenWidth, float screenHeight) {
	fontName = gTextures.fontKarmaFuture;
	font = gTextures.fontKarmaFuture;
	thePigs.setFont(fontName);
	thePigs.setFillColor(Color(159, 43, 104));
	thePigs.setOutlineThickness(13);
	thePigs.setOutlineColor(Color(255, 255, 255));
	thePigs.setCharacterSize(200);
	thePigs.setString("The PIGs");
	thePigs.setOrigin(thePigs.getLocalBounds().width / 2, thePigs.getLocalBounds().height / 2);
	thePigs.setPosition(screenWidth / 2, screenHeight / 5);
	Option = 0;
	float centerX = screenWidth / 2.2;
	float startY = screenHeight / 2.5;
	float spacing = screenHeight / 10;
	Textures[0] = gTextures.buttonPlay;
	Textures[1] = gTextures.buttonVolume;
	Textures[2] = gTextures.buttonSettings;
	Textures[3] = gTextures.buttonLeaderboard;
	Textures[4] = gTextures.buttonClose;
	//SetupMenu
	for (int i = 0; i < 5; i++) {
		Options[i].setFont(font);
		Options[i].setFillColor(Color(0, 0, 0));
		Options[i].setOutlineThickness(3);
		Options[i].setOutlineColor(Color(255, 255, 255));
		Options[i].setCharacterSize(50);
		Options[i].setOrigin(Options[i].getLocalBounds().width / 2, Options[i].getLocalBounds().height / 2);
		Options[i].setPosition(centerX, startY + (i * spacing));

		Buttons[i].setTexture(Textures[i]);
		Buttons[i].setOrigin(Buttons[i].getLocalBounds().width / 2, Buttons[i].getLocalBounds().height / 2);
		Buttons[i].setPosition(centerX - 60, startY + 25 + (i * spacing));
		if (i != 4) { Buttons[i].setScale(3.5, 3.5); }
		else Buttons[i].setScale(4.5, 4.5);
	}
	Options[0].setString("Play");
	Options[1].setString("Audio");
	Options[2].setString("Credit");
	Options[3].setString("How to play");
	Options[4].setString("Exit");

	Options[Option].setCharacterSize(60);
}

void Menu::draw(RenderWindow& Window) {
	Window.draw(thePigs);
	for (int i = 0; i < 5; i++) {
		Window.draw(Options[i]);
		Window.draw(Buttons[i]);
	}
}

void Menu::Up() {
	if (Option >= 0) {
		Options[Option].setCharacterSize(50);
		Option--;
		if (Option == -1) Option = 4;
		Options[Option].setCharacterSize(60);
	}
}

void Menu::Down() {
	if (Option <= 4) {
		Options[Option].setCharacterSize(50);
		Option++;
		if (Option == 5) Option = 0;
		Options[Option].setCharacterSize(60);
	}

}

void Menu::select(int k) {
	Option = k;
}

Menu::~Menu() {}