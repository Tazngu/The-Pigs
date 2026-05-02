#include "dangers.h"

//huongxoay==1 ngang, ==2 doc
Saw::Saw(Vector2f position, float range, int huongxoay) {
    sawSprite.setPosition(position);
    startPos = position;
    movementRange = range;
    ngang = 100.0f;  //tocdodichuyen
    xoay = 360.0f;  //tocdoxoay
    lechtrai = true;
    lechtren = true;
    direction = huongxoay;
    sizeScale = 1;
}

void Saw::updateMovement(float deltaTime) {
    float currentX = sawSprite.getPosition().x;
    float currentY = sawSprite.getPosition().y;
    switch (direction) {
        case 1:
            if (lechtrai) {
                sawSprite.move(ngang * deltaTime, 0);
                if (currentX > startPos.x + movementRange) {
                    lechtrai = false;
                }
            }
            else {
                sawSprite.move(-ngang * deltaTime, 0);
                if (currentX < startPos.x - movementRange) {
                    lechtrai = true;
                }
            }
            break;

        case 2:
            if (lechtren) {
                sawSprite.move(0, -ngang * deltaTime);
                if (currentY < startPos.y - movementRange) {
                    lechtren = false;
                }
            }
            else {
                sawSprite.move(0, ngang * deltaTime);
                if (currentY > startPos.y + movementRange) {
                    lechtren = true;
                }
            }
            break;
    }
    sawSprite.rotate(xoay * deltaTime);
}

void Saw::drawsaw(RenderWindow& window) {
    window.draw(sawSprite);
}

void Saw::texturesaw(Texture& texture) {
    sawSprite.setTexture(texture);
    sawSprite.setOrigin(sawSprite.getLocalBounds().width / 2, sawSprite.getLocalBounds().height / 2); //Quay quanh tam
}

void Saw::scale(float x, float y) {
    sawSprite.setScale(x, y);
    sizeScale = x;
}

Vector2f Saw::getPos() {
    return sawSprite.getPosition();
}

float Saw::bankinh(float sizeScale) {
    return sawSprite.getLocalBounds().width * sizeScale / 2;
}

FloatRect Saw::ria() {
    return sawSprite.getGlobalBounds();
}

float Saw::getScale() {
    return sizeScale;
}