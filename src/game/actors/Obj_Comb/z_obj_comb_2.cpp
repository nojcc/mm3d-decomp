/* armcc 5.04 b82 matched TU. */
/* func_8098D8C8 (0x3B6F10): lets out what was in it. Written from the game's code. */
#include "global.h"
#include "game/actors/Obj_Comb/z_obj_comb.h"

extern "C" {

void func_8098D8C8(ObjComb* self, PlayState* play) {
    s32 count = OBJCOMB_GET_F(&self->actor);
    s32 rotZ;
    s32 i = 0;

    self->unk_1B6 = 0;
    if (self->actionFunc == func_8098DC60) {
        rotZ = 2;
    } else {
        rotZ = 1;
    }
    for (; i < count; i++) {
        if (Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BEE, self->actor.world.pos.x, self->actor.world.pos.y,
                        self->actor.world.pos.z, 0, 0, 0, rotZ, 1) != NULL) {
            self->unk_1B6 = 1;
        }
    }
}
}
