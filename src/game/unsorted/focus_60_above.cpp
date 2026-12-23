/* armcc 5.04 b82 matched TU. */
/* FUN_00436cc4 (0x436CC4): runs its function and puts the focus 60 above the position. Written from the game's code. */
#include "global.h"

typedef struct Unk436CC4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ ActorFunc actionFunc;
} Unk436CC4;

extern "C" {

static inline void Actor_SetFocusHeight(Actor* actor, f32 height) {
    CopyF32(&actor->focus.pos.x, &actor->world.pos.x);
    actor->focus.pos.y = actor->world.pos.y + height;
    CopyF32(&actor->focus.pos.z, &actor->world.pos.z);
}

void FUN_00436cc4(Unk436CC4* self, PlayState* play) {
    self->actionFunc(&self->actor, play);
    Actor_SetFocusHeight(&self->actor, 60.0f);
}
}
