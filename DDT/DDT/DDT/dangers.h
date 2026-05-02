#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
using namespace std;
class Saw {
private:
    Sprite sawSprite;
    Vector2f startPos;
    float movementRange;
    float ngang;
    float xoay;
    bool lechtrai;
    int direction;
    bool lechtren;
    float sizeScale;
public:
    Saw(Vector2f position, float range, int huongxoay);
    void updateMovement(float deltaTime);
    void drawsaw(RenderWindow& window);
    void texturesaw(Texture& texture);

    void scale(float x, float y);
    Vector2f getPos();
    float bankinh(float sizeScale);
    FloatRect ria();
    float getScale();
};

class Spikes {
private:
    Sprite spikeSprite;
public:
    Spikes(Vector2f pos) {
        spikeSprite.setPosition(pos);
    }
    void drawspike(RenderWindow& window) {
        window.draw(spikeSprite);
    }
    FloatRect getBounds() {
        return spikeSprite.getGlobalBounds();
    }
    void texturespike(Texture& texture) {
        spikeSprite.setTexture(texture);
    }
    void setPos(Vector2f pos) {
        spikeSprite.setPosition(pos);
    }
};