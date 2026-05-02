#include "Block.h"

Block::Block(Vector2f startPos) {
    block.setPosition(startPos);
}

void Block::drawBlock(RenderWindow& window) {
    window.draw(block);
}

FloatRect Block::ria() {
    return block.getGlobalBounds();
}

void Block::texture(Texture& texture) {
    block.setTexture(texture);
}

void Block::scale(float x, float y) {
    block.setScale(x, y);
}