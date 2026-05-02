#include "howtoplay.h"
#include "gameTextures.h"

howtoplay::howtoplay(float screenWidth, float screenHeight) {
	font = gTextures.fontKarmaFuture;

	Title.setFont(font);
	Title.setString("How to play");
	Title.setFillColor(Color(0, 0, 0));
	Title.setOutlineColor(Color::White);
	Title.setOutlineThickness(10);
	Title.setCharacterSize(120);
	Title.setOrigin(Title.getLocalBounds().width / 2, Title.getLocalBounds().height / 2);
	Title.setPosition(screenWidth/2, screenHeight/8);

	player1.setFont(font);
	player1.setString("Player 1");
	player1.setFillColor(Color(198, 57, 57));
	player1.setOutlineColor(Color::White);
	player1.setOutlineThickness(5);
	player1.setCharacterSize(70);
	player1.setOrigin(player1.getLocalBounds().width / 2, player1.getLocalBounds().height / 2);
	player1.setPosition(screenWidth / 4 - 30, screenHeight / 4 + 25);

	player2.setFont(font);
	player2.setString("Player 2");
	player2.setFillColor(Color(0, 64, 255));
	player2.setOutlineColor(Color::White);
	player2.setOutlineThickness(5);
	player2.setCharacterSize(70);
	player2.setOrigin(player2.getLocalBounds().width / 2, player2.getLocalBounds().height / 2);
	player2.setPosition(screenWidth / 4 + 790, screenHeight / 4 + 25);

	move.setFont(font);
	move.setString("- Move");
	move.setFillColor(Color(0, 0, 0));
	move.setOutlineColor(Color::White);
	move.setOutlineThickness(5);
	move.setCharacterSize(60);
	move.setOrigin(move.getLocalBounds().width / 2, move.getLocalBounds().height / 2);

	jump.setFont(font);
	jump.setString("- Jump");
	jump.setFillColor(Color(0, 0, 0));
	jump.setOutlineColor(Color::White);
	jump.setOutlineThickness(5);
	jump.setCharacterSize(60);
	jump.setOrigin(jump.getLocalBounds().width / 2, jump.getLocalBounds().height / 2);

	interact.setFont(font);
	interact.setString("- Interact");
	interact.setFillColor(Color(0, 0, 0));
	interact.setOutlineColor(Color::White);
	interact.setOutlineThickness(5);
	interact.setCharacterSize(60);
	interact.setOrigin(interact.getLocalBounds().width / 2, interact.getLocalBounds().height / 2);

	returN.setFont(font);
	returN.setString("- Pause and Return");
	returN.setFillColor(Color(0, 0, 0));
	returN.setOutlineColor(Color::White);
	returN.setOutlineThickness(5);
	returN.setCharacterSize(40);
	returN.setOrigin(returN.getLocalBounds().width / 2, returN.getLocalBounds().height / 2);
	returN.setPosition(screenWidth / 2, screenHeight - 60);
}

void howtoplay::HTPdraw(RenderWindow& Window)
{
	int screenWidth = 24 * 64;
	int screenHeight = 14 * 64;
	Window.draw(Title);
	Window.draw(player1);
	Window.draw(player2);

	move.setPosition(screenWidth / 4 + 40, screenHeight / 2 - 60);
	Window.draw(move);
	move.setPosition(screenWidth / 4 + 870, screenHeight / 2 - 60);
	Window.draw(move);

	jump.setPosition(screenWidth / 4 - 20, screenHeight / 2 + 120);
	Window.draw(jump);
	jump.setPosition(screenWidth / 4 + 820, screenHeight / 2+ 120);
	Window.draw(jump);

	interact.setPosition(screenWidth / 4 + 40, screenHeight - 175);
	Window.draw(interact);
	interact.setPosition(screenWidth / 4 + 880, screenHeight - 175);
	Window.draw(interact);

	Window.draw(returN);
}
