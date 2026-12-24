/* armcc 5.04 b82 matched TU. */
/* FUN_0030f384 (0x30F384): sets the action function at +0x20C to FUN_00341f54 when the actor is less than 120 from the
 * player. Written from the game's code. */
#include "global.h"
#include "unk_30f384.h"

extern "C" {

void FUN_00341f54(Unk30F384* self, PlayState* play); // 0x341F54, not read yet

void FUN_0030f384(Unk30F384* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 120.0f) {
        self->actionFunc = FUN_00341f54;
    }
}
}
