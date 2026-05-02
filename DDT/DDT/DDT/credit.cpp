#include "credit.h"
#include "gameTextures.h"

creditMenu::creditMenu(float screenWidth, float screenHeight) {
	font = gTextures.fontKarmaFuture;
	Title.setFont(font);
	Title.setString("Created by");
	Title.setFillColor(Color(0, 0, 0));
	Title.setOutlineColor(Color::White);
	Title.setOutlineThickness(10);
	Title.setCharacterSize(120);
	Title.setOrigin(Title.getLocalBounds().width / 2, Title.getLocalBounds().height / 2);
	Title.setPosition(screenWidth / 2, screenHeight / 8);

	dang.setFont(font);
	dang.setString("Hoang Hai Dang B24DCAT038");
	dang.setFillColor(Color::Black);
	dang.setOutlineColor(Color::White);
	dang.setCharacterSize(50);
	dang.setOutlineThickness(4);
	dang.setPosition(screenWidth/4 + 50, screenHeight*1.5/5);

	duc.setFont(font);
	duc.setString("Dinh Van Duc B24DCAT059");
	duc.setFillColor(Color::Black);
	duc.setOutlineColor(Color::White);
	duc.setCharacterSize(50);
	duc.setOutlineThickness(4);
	duc.setPosition(screenWidth/4 + 50, screenHeight * 1.5 / 5 + 100);

	tan.setFont(font);
	tan.setString("Tran Duy Tan B24DCAT246");
	tan.setFillColor(Color::Black);
	tan.setOutlineColor(Color::White);
	tan.setCharacterSize(50);
	tan.setOutlineThickness(4);
	tan.setPosition(screenWidth/4 + 50, screenHeight * 1.5 / 5 + 200);

	github.setFont(font);
	github.setString("https://github.com/BTL-Cpp-PTIT");
	github.setFillColor(Color::Black);
	github.setOutlineColor(Color::White);
	github.setCharacterSize(40);
	github.setOutlineThickness(4);
	github.setPosition(screenWidth / 2 - 120, screenHeight -63*4);

	fb.setFont(font);
	fb.setString("Dang Hoang");
	fb.setFillColor(Color::Black);
	fb.setOutlineColor(Color::White);
	fb.setCharacterSize(50);
	fb.setOutlineThickness(4);
	fb.setPosition(screenWidth / 2 -120, screenHeight - 62*2- 32);

	returN.setFont(font);
	returN.setString("Return");
	returN.setFillColor(Color::Black);
	returN.setOutlineColor(Color::White);
	returN.setCharacterSize(50);
	returN.setOutlineThickness(4);
	returN.setPosition(screenWidth - 4 * 64 + 10, screenHeight - 64 - 32);
}

void creditMenu::creditdraw(RenderWindow& Window)
{
	Window.draw(Title);
	Window.draw(dang);
	Window.draw(duc);
	Window.draw(tan);
	Window.draw(github);
	Window.draw(fb);
	Window.draw(returN);
}