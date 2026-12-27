/* armcc 5.04 b82. FUN_00436cc4 is NON_MATCHING: see the comment on it. */
/* FUN_00436cc4 (0x436CC4): runs its function and puts the focus 60 above the position. Written from the game's code. */
#include "global.h"

typedef struct Unk436CC4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ ActorFunc actionFunc;
} Unk436CC4;

extern "C" {

#ifdef NON_MATCHING
// 7 words off. It matches with the focus set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_00436cc4(Unk436CC4* self, PlayState* play) {
    self->actionFunc(&self->actor, play);
    CopyF32(&self->actor.focus.pos.x, &self->actor.world.pos.x);
    self->actor.focus.pos.y = self->actor.world.pos.y + 60.0f;
    CopyF32(&self->actor.focus.pos.z, &self->actor.world.pos.z);
}
#endif
}
