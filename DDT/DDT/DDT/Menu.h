#pragma once
#include<SFML/Graphics.hpp>
#include<iostream>
#include"SettingMenu.h"
using namespace std;
using namespace sf;
class Menu {
private:
	int Option;
	Font font;
	Text thePigs;
	Font fontName;
public:
	Text Options[5];
	Sprite Buttons[5];
	Texture Textures[5];
	Menu(float screenWidth, float screenHeight);
	void draw(RenderWindow& Window);
	void Up();
	void Down();
	void select(int k);
	int getSelected() {
		return Option;
	}
	~Menu();
};