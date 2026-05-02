#pragma once

#include<SFML/Graphics.hpp>
#include<iostream>
using namespace std;
using namespace sf;

class howtoplay {
private:
	Font font;
	Text Title, player1, player2, move, jump, interact, returN;
public:
	howtoplay(float screenWidth, float screenHeight);
	void HTPdraw(RenderWindow& Window);
};