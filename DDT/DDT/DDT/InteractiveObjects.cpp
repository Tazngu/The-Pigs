#include "InteractiveObjects.h"
#include "gameTextures.h"
#include "iostream"

// BUTTON

Button::Button(Vector2f position, Vector2f size, int id) {
    Texture tempTexture;
    tempTexture.create(size.x, size.y);
    sprite.setTexture(tempTexture);
    sprite.setPosition(position);
    isPressed = false;
    buttonID = id;
}

void Button::update(PLAYERS& player1, PLAYERS& player2, std::vector<pushableBlock>& pblocks) {
    bool check = isPressed;
    bool playerOnButton = player1.getBound().intersects(getBounds()) ||
        player2.getBound().intersects(getBounds());
    bool blockOnButton = false;
    for (auto& pblock : pblocks) {
        if (pblock.getBound().intersects(getBounds())) {
            blockOnButton = true;
            break;
        }
    }
    isPressed = (playerOnButton || blockOnButton);
    if (!check && isPressed) {
        gTextures.gameAudio.Button.play();
    }
}

void Button::draw(RenderWindow& window) {
    window.draw(sprite);
}

// LEVER

Lever::Lever(Vector2f position, Vector2f size, int id) {
    Texture tempTexture;
    tempTexture.create(size.x, size.y);
    sprite.setTexture(tempTexture);
    sprite.setPosition(position);
    isActivated = false;
    leverID = id;
    wasFPressed = false;
    wasRControlPressed = false;
}

void Lever::update(PLAYERS& player1, PLAYERS& player2) {
    FloatRect leverBounds = getBounds();

    bool p1Interact = Keyboard::isKeyPressed(Keyboard::F);
    bool p2Interact = Keyboard::isKeyPressed(Keyboard::RShift);

    bool p1CanActivate = leverBounds.intersects(player1.getBound()) && p1Interact;
    bool p2CanActivate = leverBounds.intersects(player2.getBound()) && p2Interact;

    if ((p1CanActivate && p1Interact && !wasFPressed) ||
        (p2CanActivate && p2Interact && !wasRControlPressed)) {
        gTextures.gameAudio.Lever.play();
        toggle();
    }

    wasFPressed = p1Interact;
    wasRControlPressed = p2Interact;
}

void Lever::draw(RenderWindow& window) {
    window.draw(sprite);
}

// Moving Block

MovingBlock::MovingBlock(Vector2f start, Vector2f end, Vector2f size, float spd, bool horizontal, bool carry, int id, int num) {
    Texture tempTexture;
    tempTexture.create(size.x, size.y);
    sprite.setTexture(tempTexture);
    sprite.setPosition(start);
    startPos = start;
    endPos = end;
    speed = spd;
    isMoving = false;
    moveDirection = true;
    isHorizontal = horizontal;
    carryPlayer = carry;
    blockID = id;
    this->num = num;
}

void MovingBlock::update(float deltaTime, std::vector<Button>& buttons, std::vector<Lever>& levers) {
    bool anyButtonPressed = false;
    int cnt = 0;
    int rnum = getNum();
    for (int buttonID : controlledByButtons) {
        for (auto& button : buttons) {
            if (button.getID() == buttonID && button.getState()) {
                cnt++;
                if (cnt == num) {
                    anyButtonPressed = true;
                    break;
                }
            }
        }
        if (anyButtonPressed) break;
    }

    bool anyLeverActivated = false;
    cnt = 0;
    for (int leverID : controlledByLevers) {
        for (auto& lever : levers) {
            if (lever.getID() == leverID && lever.getState()) {
                cnt++;
                if (cnt == num) {
                    anyLeverActivated = true;
                    break;
                }
            }
        }
        if (anyLeverActivated) break;
    }

    isMoving = (anyButtonPressed || anyLeverActivated);

    Vector2f currentPos = sprite.getPosition();
    Vector2f targetPos;

    if (isMoving) {
        targetPos = endPos;
    }
    else {
        targetPos = startPos;
    }

    Vector2f direction = targetPos - currentPos;
    float distance = sqrt(direction.x * direction.x + direction.y * direction.y);

    if (distance > 1.0f) {
        direction = direction / distance;
        sprite.move(direction * speed * deltaTime);
    }
    else {
        sprite.setPosition(targetPos);
    }
}

Vector2f MovingBlock::getSpeed() {
    Vector2f currentPos = sprite.getPosition();
    Vector2f targetPos;
    if (isMoving) {
        targetPos = endPos;
    }
    else {
        targetPos = startPos;
    }
    Vector2f direction = targetPos - currentPos;
    float distance = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (distance > 1.0f) {
        direction = direction / distance;
        return direction * speed;
    }
    return Vector2f(0, 0);
}

void MovingBlock::draw(RenderWindow& window) {
    window.draw(sprite);
}

// KEY
Key::Key(Vector2f position, int id) {
    Texture tempTexture;
    tempTexture.create(64, 64);
    sprite.setTexture(gTextures.key);
    sprite.setPosition(position);
    sprite.setColor(Color::Yellow);
    keyID = id;
    isCollected = false;
    bounds = sprite.getGlobalBounds();
}

void Key::update(PLAYERS& player1, PLAYERS& player2) {
    if (isCollected) return;

    if (player1.getBound().intersects(getBounds()) ||
        player2.getBound().intersects(getBounds())) {
        gTextures.gameAudio.keyCollect.play();
        isCollected = true;
    }
}

void Key::draw(RenderWindow& window) {
    if (!isCollected) {
        window.draw(sprite);
    }
}