/* armcc 5.04 b82 matched TU. */
/* FUN_004fff10 (0x4FFF10): speeds the actor back up when it sinks. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004fff10(PlayState* play, Actor* actor) {
    func_800B4AEC(play, actor, 50.0f);
    if (actor->world.pos.y - actor->floorHeight < 30.0f) {
        FUN_001e62f0(actor, play, -6.0f);
    } else {
        FUN_001ef444(actor, play);
    }
}
}
