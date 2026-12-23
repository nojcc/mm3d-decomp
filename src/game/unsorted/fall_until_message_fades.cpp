/* armcc 5.04 b82 matched TU. */
/* FUN_003beedc (0x3BEEDC): falls, keeps its focus above itself, and starts FUN_002ab834 when a message is fading.
 * Written from the game's code. */
#include "global.h"

typedef void (*Unk3BEEDCActionFunc)(struct Unk3BEEDC* self, PlayState* play);

typedef struct Unk3BEEDC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x514];
    /* 0x70C */ Unk3BEEDCActionFunc actionFunc;
} Unk3BEEDC;

extern "C" {

void FUN_003beedc(Unk3BEEDC* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == 2) {
        self->actionFunc = FUN_002ab834;
    }
    Actor_MoveWithGravity(&self->actor);
    Math_Vec3f_Copy(&self->actor.focus.pos, &self->actor.world.pos);
    self->actor.focus.pos.y += 10.0f;
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, 4);
}
}
