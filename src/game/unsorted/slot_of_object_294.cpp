/* armcc 5.04 b82 matched TU. */
/* FUN_0036bc78 (0x36BC78): initializes the actor and finds its object's slot, one id later in scene 114. Written from
 * the game's code. */
#include "global.h"

struct Unk36BC78 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x280];
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ s32 unk_47C;
    /* 0x480 */ s32 unk_480;
    /* 0x484 */ char unk_484[0xF8];
    /* 0x57C */ f32 unk_57C;
}; // size = 0x580

extern "C" {

void FUN_0036bc78(Unk36BC78* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, D_006881CC);
    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    self->unk_478 = 0;
    s16 objectId = 0x294;
    if (play->sceneNum == 114) {
        self->unk_478 = 1;
        objectId = 0x295;
    }
    self->unk_47C = Object_GetSlot(&play->objectCtx, objectId);
    self->unk_480 = Object_GetSlot(&play->objectCtx, 0x296);
    self->unk_57C = 1.0f;
}
}
