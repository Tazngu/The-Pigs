#pragma once
#include<SFML/Graphics.hpp>
#include "playerMovement.h"
#include "Block.h"
#include "dangers.h"
#include "pushableBlock.h"
#include "InteractiveObjects.h" 
#include<vector>
using namespace sf;
class VACHAM {
public:
    //static de goi chung, khong phai goi tung block
    //normal block
    static bool touched(FloatRect player, Block& block);
    static void standing(PLAYERS& player, Block& block);

    //saw
    static bool saw(PLAYERS& player, Saw& saw);

    //pushable block
    static bool ptouched(FloatRect player, pushableBlock& block);
    static void pstanding(PLAYERS& player, pushableBlock& block, std::vector<Block>& blocks);
    static bool blockTouched(pushableBlock& pblock, Block& block);
    static void blockStanding(pushableBlock& pblock, Block& block);
    static bool wallBlocked(pushableBlock& pblock, std::vector<Block>& blocks);


    static bool pushableBlockTouched(pushableBlock& pb1, pushableBlock& pb2);
    static void pushableBlockStanding(pushableBlock& pb1, pushableBlock& pb2);

    //moving block
    static void movingBlockStanding(PLAYERS& player, MovingBlock& movingBlock);
    static void pushableMovingBlockStanding(pushableBlock& pb, MovingBlock& movingBlock);
    static void movingBlockStaticStanding(MovingBlock& movingBlock, Block& staticBlock);
};