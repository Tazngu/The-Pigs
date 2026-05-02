#include "vacham.h"
#include<algorithm>

bool VACHAM::touched(FloatRect player, Block& block) {
    return player.intersects(block.ria());
}

bool VACHAM::saw(PLAYERS& player, Saw& saw) {
    FloatRect riabody = player.getBound();
    float scale = saw.getScale();
    Vector2f sawCenter = saw.getPos();
    float canhHV = saw.bankinh(scale) * sqrt(2);
    FloatRect HVtrongSaw(sawCenter.x - canhHV / 2, sawCenter.y - canhHV / 2, canhHV, canhHV);
    return riabody.intersects(HVtrongSaw);
}

void VACHAM::standing(PLAYERS& player, Block& block) {
    FloatRect riabody = player.getBound();
    FloatRect riablock = block.ria();
    if (!riabody.intersects(riablock)) {
        return;
    }

    //phai cong width vi no da xuyen qua nhau roi
    float vachamtrai = riabody.left + riabody.width - riablock.left;
    float vachamphai = riablock.left + riablock.width - riabody.left;
    float vachamduoi = riablock.top + riablock.height - riabody.top;
    float vachamtren = riabody.top + riabody.height - riablock.top;

    float maxxuyen = min({ vachamtrai,vachamphai,vachamtren,vachamduoi });
    if (maxxuyen == vachamtren && player.getSpeed().y >= -5.0f) {
        player.setPos(Vector2f(player.getPos().x, riablock.top - riabody.height));
        player.setSpeed(Vector2f(player.getSpeed().x, 0));
        player.isOnGround = true;

    }
    else if (maxxuyen == vachamduoi && player.getSpeed().y <= 0) {
        player.setPos(Vector2f(player.getPos().x, riablock.top + riablock.height));
        player.setSpeed(Vector2f(player.getSpeed().x, 0));
    }
    else if (maxxuyen == vachamphai) {
        player.setPos(Vector2f(riablock.left + riablock.width, player.getPos().y));
        player.setSpeed(Vector2f(0, player.getSpeed().y));
    }
    else if (maxxuyen == vachamtrai) {
        player.setPos(Vector2f(riablock.left - riabody.width, player.getPos().y));
        player.setSpeed(Vector2f(0, player.getSpeed().y));
    }
}

bool VACHAM::ptouched(FloatRect player, pushableBlock& block) {
    return player.intersects(block.getBound());
}

void VACHAM::pstanding(PLAYERS& player, pushableBlock& block, std::vector<Block>& blocks) {
    FloatRect riabody = player.getBound();
    FloatRect riablock = block.getBound();
    if (!riabody.intersects(riablock)) {
        return;
    }

    //phai cong width vi no da xuyen qua nhau roi
    float vachamtrai = riabody.left + riabody.width - riablock.left;
    float vachamphai = riablock.left + riablock.width - riabody.left;
    float vachamduoi = riablock.top + riablock.height - riabody.top;
    float vachamtren = riabody.top + riabody.height - riablock.top;

    float maxxuyen = min({ vachamtrai,vachamphai,vachamtren,vachamduoi });

    bool isPushing = false;
    int playerNum = player.getNumb();
    bool wallBlocked = VACHAM::wallBlocked(block, blocks);
    if (!wallBlocked) {
        if (player.getPos().x < block.getPos().x) {
            if (player.getSpeed().x > 0) {
                if ((playerNum == 1 && Keyboard::isKeyPressed(Keyboard::F)) ||
                    (playerNum == 2 && Keyboard::isKeyPressed(Keyboard::RShift))) {
                    isPushing = true;
                }
            }
        }
        else if (player.getPos().x > block.getPos().x) {
            if (player.getSpeed().x < 0) {
                if ((playerNum == 1 && Keyboard::isKeyPressed(Keyboard::F)) ||
                    (playerNum == 2 && Keyboard::isKeyPressed(Keyboard::RShift))) {
                    isPushing = true;
                }
            }
        }
    }
    player.setPushing(isPushing);
    if (!isPushing || wallBlocked) {
        block.setSpeed(Vector2f(0, block.getSpeed().y));
    }
    if (maxxuyen == vachamtren && player.getSpeed().y >= -5.0f) {
        player.setPos(Vector2f(player.getPos().x, riablock.top - riabody.height));
        player.setSpeed(Vector2f(player.getSpeed().x, 0));
        player.isOnGround = true;

    }
    else if (maxxuyen == vachamduoi && player.getSpeed().y <= 0) {
        player.setPos(Vector2f(player.getPos().x, riablock.top + riablock.height));
        player.setSpeed(Vector2f(player.getSpeed().x, 0));
    }
    else if (maxxuyen == vachamtrai && !isPushing) {
        player.setPos(Vector2f(riablock.left - riabody.width, player.getPos().y));
        player.setSpeed(Vector2f(0, player.getSpeed().y));
        block.setSpeed(Vector2f(0, block.getSpeed().y));
    }
    else if (maxxuyen == vachamphai && !isPushing) {
        player.setPos(Vector2f(riablock.left + riablock.width, player.getPos().y));
        player.setSpeed(Vector2f(0, player.getSpeed().y));
        block.setSpeed(Vector2f(0, block.getSpeed().y));
    }
    else if ((maxxuyen == vachamtrai || maxxuyen == vachamphai) && isPushing && !wallBlocked) {
        block.setSpeed(Vector2f(player.getSpeed().x, block.getSpeed().y));
    }
}

bool VACHAM::wallBlocked(pushableBlock& pblock, std::vector<Block>& blocks) {
    FloatRect pblockBounds = pblock.getBound();
    float pblockTop = pblock.getPos().y + pblockBounds.height / 2;
    for (auto& block : blocks) {
        if (blockTouched(pblock, block)) {
            FloatRect blockBounds = block.ria();
            float blockTop = blockBounds.top + blockBounds.height / 2;
            float deltaY = fabs(pblockTop - blockTop);

            if (deltaY < pblockBounds.height * 0.3f) {
                FloatRect pblockRect = pblock.getBound();
                FloatRect blockRect = block.ria();
                float vachamtrai = pblockRect.left + pblockRect.width - blockRect.left;
                float vachamphai = blockRect.left + blockRect.width - pblockRect.left;
                float vachamtren = pblockRect.top + pblockRect.height - blockRect.top;
                float vachamduoi = blockRect.top + blockRect.height - pblockRect.top;
                float maxxuyen = std::min({ vachamtrai, vachamphai, vachamtren, vachamduoi });
                if (maxxuyen == vachamtrai || maxxuyen == vachamphai) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool VACHAM::blockTouched(pushableBlock& pblock, Block& block) {
    return pblock.getBound().intersects(block.ria());
}

void VACHAM::blockStanding(pushableBlock& pblock, Block& block) {
    FloatRect riapblock = pblock.getBound();
    FloatRect riablock = block.ria();
    if (!riapblock.intersects(riablock)) {
        return;
    }
    float vachamtrai = riapblock.left + riapblock.width - riablock.left;
    float vachamphai = riablock.left + riablock.width - riapblock.left;
    float vachamtren = riapblock.top + riapblock.height - riablock.top;
    float vachamduoi = riablock.top + riablock.height - riapblock.top;
    float maxxuyen = std::min({ vachamtrai, vachamphai, vachamtren, vachamduoi });
    if (maxxuyen == vachamtren && pblock.getSpeed().y >= -5.0f) {
        pblock.setPos(Vector2f(pblock.getPos().x, riablock.top - riapblock.height));
        pblock.setSpeed(Vector2f(pblock.getSpeed().x, 0));
    }
    else if (maxxuyen == vachamduoi && pblock.getSpeed().y <= 0) {
        pblock.setPos(Vector2f(pblock.getPos().x, riablock.top + riablock.height));
        pblock.setSpeed(Vector2f(pblock.getSpeed().x, 0));
    }
    else if (maxxuyen == vachamtrai) {
        pblock.setPos(Vector2f(riablock.left - riapblock.width, pblock.getPos().y));
        pblock.setSpeed(Vector2f(0, pblock.getSpeed().y));
    }
    else if (maxxuyen == vachamphai) {
        pblock.setPos(Vector2f(riablock.left + riablock.width, pblock.getPos().y));
        pblock.setSpeed(Vector2f(0, pblock.getSpeed().y));
    }
}

bool VACHAM::pushableBlockTouched(pushableBlock& pb1, pushableBlock& pb2) {
    return pb1.getBound().intersects(pb2.getBound());
}

void VACHAM::pushableBlockStanding(pushableBlock& pb1, pushableBlock& pb2) {
    FloatRect bounds1 = pb1.getBound();
    FloatRect bounds2 = pb2.getBound();

    if (!bounds1.intersects(bounds2)) return;

    float overlapLeft = bounds1.left + bounds1.width - bounds2.left;
    float overlapRight = bounds2.left + bounds2.width - bounds1.left;
    float overlapTop = bounds1.top + bounds1.height - bounds2.top;
    float overlapBottom = bounds2.top + bounds2.height - bounds1.top;

    float minOverlap = min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

    /*if (minOverlap == overlapTop && pb1.getSpeed().y >= -5.0f) {
        pb1.setPos(Vector2f(pb1.getPos().x, bounds2.top - bounds1.height));
        pb1.setSpeed(Vector2f(pb1.getSpeed().x, 0));
        pb1.setOnGround(true);
    }
    else if (minOverlap == overlapBottom && pb1.getSpeed().y <= 0) {
        pb1.setPos(Vector2f(pb1.getPos().x, bounds2.top + bounds2.height));
        pb1.setSpeed(Vector2f(pb1.getSpeed().x, 0));
    }
    else if (minOverlap == overlapRight) {
        pb1.setPos(Vector2f(bounds2.left + bounds2.width, pb1.getPos().y));
        pb1.setSpeed(Vector2f(0, pb1.getSpeed().y));
    }
    else if (minOverlap == overlapLeft) {
        pb1.setPos(Vector2f(bounds2.left - bounds1.width, pb1.getPos().y));
        pb1.setSpeed(Vector2f(0, pb1.getSpeed().y));
    }*/
    if (pb1.getSpecial() && pb1.getSpeed().y > 0) {
        pb1.setPos(Vector2f(pb1.getPos().x, bounds2.top - bounds1.height));
        pb1.setSpeed(Vector2f(pb1.getSpeed().x, 0));
        pb1.setOnGround(true);
    }
    else {
        float minOverlap = min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

        if (minOverlap == overlapTop && pb1.getSpeed().y >= -5.0f) {
            pb1.setPos(Vector2f(pb1.getPos().x, bounds2.top - bounds1.height));
            pb1.setSpeed(Vector2f(pb1.getSpeed().x, 0));
            pb1.setOnGround(true);
        }
        else if (minOverlap == overlapBottom && pb1.getSpeed().y <= 0) {
            if (!pb2.getSpecial()) pb1.setPos(Vector2f(pb1.getPos().x, bounds2.top + bounds2.height));
            pb1.setSpeed(Vector2f(pb1.getSpeed().x, 0));
        }
        else if (minOverlap == overlapRight) {
            pb1.setPos(Vector2f(bounds2.left + bounds2.width, pb1.getPos().y));
            pb1.setSpeed(Vector2f(0, pb1.getSpeed().y));
        }
        else if (minOverlap == overlapLeft) {
            pb1.setPos(Vector2f(bounds2.left - bounds1.width, pb1.getPos().y));
            pb1.setSpeed(Vector2f(0, pb1.getSpeed().y));
        }
    }
}

void VACHAM::movingBlockStanding(PLAYERS& player, MovingBlock& movingBlock) {
    FloatRect playerBounds = player.getBound();
    FloatRect blockBounds = movingBlock.getBounds();

    if (!playerBounds.intersects(blockBounds)) return;

    float overlapLeft = playerBounds.left + playerBounds.width - blockBounds.left;
    float overlapRight = blockBounds.left + blockBounds.width - playerBounds.left;
    float overlapTop = playerBounds.top + playerBounds.height - blockBounds.top;
    float overlapBottom = blockBounds.top + blockBounds.height - playerBounds.top;

    float minOverlap = min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

    if (minOverlap == overlapTop && player.getSpeed().y >= -5.0f) {
        /*player.setPos(Vector2f(player.getPos().x, blockBounds.top - playerBounds.height));
        player.setSpeed(Vector2f(player.getSpeed().x, 0));
        player.isOnGround = true;*/
        float playerBottom = playerBounds.top + playerBounds.height;
        float blockTop = blockBounds.top;
        float verticalDistance = playerBottom - blockTop;

        if (verticalDistance > 1.0f) {
            player.setPos(Vector2f(player.getPos().x, blockBounds.top - playerBounds.height + 0.5f)); // +0.5f buffer
            player.setSpeed(Vector2f(player.getSpeed().x, 0));
            player.isOnGround = true;
        }
        else {
            player.isOnGround = true;
        }
    }
    else if (minOverlap == overlapBottom && player.getSpeed().y <= 0) {
        player.setPos(Vector2f(player.getPos().x, blockBounds.top + blockBounds.height));
        player.setSpeed(Vector2f(player.getSpeed().x, 0));
    }
    else if (minOverlap == overlapRight) {
        player.setPos(Vector2f(blockBounds.left + blockBounds.width, player.getPos().y));
        player.setSpeed(Vector2f(0, player.getSpeed().y));
    }
    else if (minOverlap == overlapLeft) {
        player.setPos(Vector2f(blockBounds.left - playerBounds.width, player.getPos().y));
        player.setSpeed(Vector2f(0, player.getSpeed().y));
    }
}

// MOVING BLOCK vs PUSHABLE BLOCK
void VACHAM::pushableMovingBlockStanding(pushableBlock& pb, MovingBlock& movingBlock) {
    FloatRect pbBounds = pb.getBound();
    FloatRect blockBounds = movingBlock.getBounds();

    if (!pbBounds.intersects(blockBounds)) return;

    float overlapLeft = pbBounds.left + pbBounds.width - blockBounds.left;
    float overlapRight = blockBounds.left + blockBounds.width - pbBounds.left;
    float overlapTop = pbBounds.top + pbBounds.height - blockBounds.top;
    float overlapBottom = blockBounds.top + blockBounds.height - pbBounds.top;

    float minOverlap = min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

    if (minOverlap == overlapTop && pb.getSpeed().y >= -5.0f) {
        pb.setPos(Vector2f(pb.getPos().x, blockBounds.top - pbBounds.height));
        pb.setSpeed(Vector2f(pb.getSpeed().x, 0));
        pb.setOnGround(true);
    }
    else if (minOverlap == overlapBottom && pb.getSpeed().y <= 0) {
        pb.setPos(Vector2f(pb.getPos().x, blockBounds.top + blockBounds.height));
        pb.setSpeed(Vector2f(pb.getSpeed().x, 0));
    }
    else if (minOverlap == overlapRight) {
        pb.setPos(Vector2f(blockBounds.left + blockBounds.width, pb.getPos().y));
        pb.setSpeed(Vector2f(0, pb.getSpeed().y));
    }
    else if (minOverlap == overlapLeft) {
        pb.setPos(Vector2f(blockBounds.left - pbBounds.width, pb.getPos().y));
        pb.setSpeed(Vector2f(0, pb.getSpeed().y));
    }
}

// MOVING BLOCK vs STATIC BLOCK
void VACHAM::movingBlockStaticStanding(MovingBlock& movingBlock, Block& staticBlock) {
    /*FloatRect movingBounds = movingBlock.getBounds();
    FloatRect staticBounds = staticBlock.ria();

    if (!movingBounds.intersects(staticBounds)) return;

    Vector2f currentPos = movingBlock.getPosition();
    Vector2f newPos = currentPos;

    float overlapLeft = movingBounds.left + movingBounds.width - staticBounds.left;
    float overlapRight = staticBounds.left + staticBounds.width - movingBounds.left;
    float overlapTop = movingBounds.top + movingBounds.height - staticBounds.top;
    float overlapBottom = staticBounds.top + staticBounds.height - movingBounds.top;

    float minOverlap = min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

    if (minOverlap == overlapLeft) {
        newPos.x = staticBounds.left - movingBounds.width;
    }
    else if (minOverlap == overlapRight) {
        newPos.x = staticBounds.left + staticBounds.width;
    }
    else if (minOverlap == overlapTop) {
        newPos.y = staticBounds.top - movingBounds.height;
    }
    else if (minOverlap == overlapBottom) {
        newPos.y = staticBounds.top + staticBounds.height;
    }

    movingBlock.setPosition(newPos);*/
}