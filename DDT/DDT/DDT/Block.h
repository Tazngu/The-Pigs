#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;

class Block{
private:
    Sprite block;
public:
    Block(Vector2f startPos);
    void drawBlock(RenderWindow& window);
    FloatRect ria();
    void texture(Texture& texture);
    void scale(float x, float y);
};