#pragma once

#include<SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;

class creditMenu {
private:
	Font font;
	Text Title, duc, dang, tan, github, fb, returN;
public:
	creditMenu(float screenWidth, float screenHeight);
	void creditdraw(RenderWindow& Window);
};