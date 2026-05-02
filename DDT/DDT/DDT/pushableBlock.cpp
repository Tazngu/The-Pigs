#include"pushableBlock.h"
#include"playerMovement.h"
pushableBlock::pushableBlock(Vector2f startPos) {
	pBlock.setPosition(startPos);
	speed = Vector2f(0, 0);
	isOnGround = false;
}

void pushableBlock::drawPBlock(RenderWindow& window) {
	window.draw(pBlock);
}

void pushableBlock::update(float deltaTime, float gravity) {
	pBlock.move(speed * deltaTime);
	if (!isOnGround) {
		speed.y += gravity * deltaTime;
	}
	isOnGround = false;
}

Vector2f pushableBlock::getSpeed() {
	return speed;
}

void pushableBlock::setSpeed(Vector2f newSpeed) {
	speed = newSpeed;
}

void pushableBlock::setOnGround(bool ground) {
	isOnGround = ground;
}

void pushableBlock::texture(Texture& texture) {
	pBlock.setTexture(texture);
}

void pushableBlock::scale(float x, float y) {
	pBlock.setScale(x, y);
}

FloatRect pushableBlock::getBound() {
	return pBlock.getGlobalBounds();
}

Vector2f pushableBlock::getPos() {
	return pBlock.getPosition();
}

void pushableBlock::setPos(Vector2f pos) {
	pBlock.setPosition(pos);
}

void pushableBlock::setSpecial(bool spec) {
	special = spec;
}

bool pushableBlock::getSpecial() {
	return special;
}