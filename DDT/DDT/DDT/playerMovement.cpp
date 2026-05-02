#include "playerMovement.h"
#include "pushableBlock.h"
#include "InteractiveObjects.h"
#include "gameTextures.h"

using namespace sf;
namespace {
    const float IDLE_ANIMATION_FPS = 8.0f;
    const float WALK_ANIMATION_FPS = 15.0f;
    const float IDLE_SPEED = 1.0f / IDLE_ANIMATION_FPS;
    const float WALK_SPEED = 1.0f / WALK_ANIMATION_FPS;
    const float JUMP_SPEED = 0.5f;
    const float DEATH_SPEED = 0.5f;
}

PLAYERS::PLAYERS(int playerNum, Vector2f startPos) {
    playerNumber = playerNum;
    body.setPosition(startPos);
    speed = Vector2f(0, 0);
    isOnGround = false;
    jumpHeight = -500.0f;
    NmoveSpeed = 200.0f;
    pushSpeed = NmoveSpeed * 0.5f;
    moveSpeed = NmoveSpeed;

    currentFrame = 0;
    animationTimer = 0;
    facingRight = true;
    currentAni = nullptr;

    setupAnis();
}

void PLAYERS::setupAnis() {
    if (playerNumber == 1) {
        idleAni.setup(&gTextures.playerAnis.player1_idle, 6, IDLE_SPEED, false);
        runAni.setup(&gTextures.playerAnis.player1_run, 6, WALK_SPEED, false);
        jumpAni.setup(&gTextures.playerAnis.player1_jump, 3, JUMP_SPEED, false);
        deathAni.setup(&gTextures.playerAnis.player1_death, 6, DEATH_SPEED, true);
    }
    else {
        idleAni.setup(&gTextures.playerAnis.player2_idle, 6, IDLE_SPEED, false);
        runAni.setup(&gTextures.playerAnis.player2_run, 6, WALK_SPEED, false);
        jumpAni.setup(&gTextures.playerAnis.player2_jump, 3, JUMP_SPEED, false);
        deathAni.setup(&gTextures.playerAnis.player2_death, 6, DEATH_SPEED, true);
    }
    switchAni(idleAni);
}

void PLAYERS::switchAni(PlayerAnimation& newAni) {
    if (currentAni != &newAni) {
        currentAni = &newAni;
        currentFrame = 0;
        animationTimer = 0;
        body.setTexture(*currentAni->texture);
        body.setTextureRect(currentAni->getFrame(currentFrame, facingRight));
    }
}

void PLAYERS::updateAnimation(float deltaTime) {
    if (!currentAni) return;
    animationTimer += deltaTime;
    if (animationTimer >= currentAni->animationSpeed) {
        animationTimer = animationTimer - currentAni->animationSpeed;
        currentFrame = (currentFrame + 1) % currentAni->totalFrames;
        body.setTextureRect(currentAni->getFrame(currentFrame, facingRight));
    }
}

void PLAYERS::updatePlayer(float deltaTime) {
    if (isDead) {
        if (gTextures.gameAudio.deathsound.getStatus() != Sound::Playing) {
            gTextures.gameAudio.Steps.stop();
            gTextures.gameAudio.deathsound.play();
        }
        updateAnimation(deltaTime);
        return;
    }
    updateFacingDirection();
    if (!isOnGround) {
        switchAni(jumpAni);
        if (speed.y < 0) {
            currentFrame = 2;
        }
        else {
            currentFrame = 1;
        }
        body.setTextureRect(jumpAni.getFrame(currentFrame, facingRight));
    }
    else {
            if (isMoving) {
                if (gTextures.gameAudio.Steps.getStatus() != Sound::Playing) {
                    gTextures.gameAudio.Steps.play();
                }
                switchAni(runAni);
            }
            else {
                switchAni(idleAni);
            }
        updateAnimation(deltaTime);
    }
    if (!isOnGround) applyGravity(800.0f, deltaTime);
    body.move(speed * deltaTime);
}

void PLAYERS::movement(vector<Block>& blocks, vector<pushableBlock>& pblocks) {
    speed.x = 0;
    isMoving = false;
    if (!checkGround(blocks, pblocks)) {
        isOnGround = false;
    }
    if (playerNumber == 1) {
        if (Keyboard::isKeyPressed(Keyboard::A)) {
            isMoving = true;
            speed.x = -moveSpeed;
        }
        else if (Keyboard::isKeyPressed(Keyboard::D)) {
            isMoving = true;
            speed.x = moveSpeed;
        }
        if (Keyboard::isKeyPressed(Keyboard::W) && isOnGround) {
            speed.y = jumpHeight;
            isOnGround = false;
        }
    }
    else {
        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            isMoving = true;
            speed.x = -moveSpeed;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Right)) {
            isMoving = true;
            speed.x = moveSpeed;
        }
        if (Keyboard::isKeyPressed(Keyboard::Up) && isOnGround) {
            speed.y = jumpHeight;
            isOnGround = false;
        }
    }
}

void PLAYERS::applyGravity(float gravity, float deltaTime) {
    speed.y += gravity * deltaTime;
}

void PLAYERS::draw(RenderWindow& window) {
    window.draw(body);
}

FloatRect PLAYERS::getBound() {
    return body.getGlobalBounds();
}

Vector2f PLAYERS::getPos() {
    return body.getPosition();
}

void PLAYERS::setPos(Vector2f pos) {
    body.setPosition(pos);
}

void PLAYERS::setSpeed(Vector2f move) {
    speed = move;
}

Vector2f PLAYERS::getSpeed() {
    return speed;
}

void PLAYERS::scale(float x, float y) {
    body.setScale(x, y);
}

void PLAYERS::setPushing(bool pushing) {
    isPushing = pushing;
    if (!isPushing) {
        moveSpeed = NmoveSpeed;
    }
    else moveSpeed = pushSpeed;
}

int PLAYERS::getNumb() {
    return playerNumber;
}

void PLAYERS::updateFacingDirection() {
    if (playerNumber == 1) {
        if (Keyboard::isKeyPressed(Keyboard::D)) {
            facingRight = true;
        }
        else if (Keyboard::isKeyPressed(Keyboard::A)) {
            facingRight = false;
        }
    }
    else {
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            facingRight = true;
        }
        else if (Keyboard::isKeyPressed(Keyboard::Left)) {
            facingRight = false;
        }
    }
}

bool PLAYERS::checkGround(vector<Block>& blocks, vector<pushableBlock>& pblocks) {
    FloatRect bounds = getBound();
    FloatRect standingArea(bounds.left, bounds.top + bounds.height, bounds.width, 10.0f);
    for (auto& block : blocks) {
        if (standingArea.intersects(block.ria())) {
            return true;
        }
    }
    for (auto& pblock : pblocks) {
        if (standingArea.intersects(pblock.getBound())) {
            return true;
        }
    }
    return false;
}

bool PLAYERS::getDead() {
    return isDead;
}

void PLAYERS::setDead(bool death) {
    isDead = death;
    if (isDead) {
        switchAni(deathAni);
        speed = Vector2f(0, 0);
    }
}