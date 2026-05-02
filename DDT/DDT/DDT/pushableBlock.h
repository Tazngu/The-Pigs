#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
class pushableBlock {
	private:
		Sprite pBlock;
		Vector2f speed;
		bool isOnGround;
		bool special = false;
	public:
		pushableBlock(Vector2f startPos);
		void texture(Texture& texture);
		void scale(float x, float y);
		void drawPBlock(RenderWindow& window);
		void update(float deltaTime, float gravity);

		FloatRect getBound();
		Vector2f getPos();
		void setPos(Vector2f pos);
		void setOnGround(bool ground);
		Vector2f getSpeed();
		void setSpeed(Vector2f newSpeed);
		bool getSpecial();
		void setSpecial(bool spec);
};