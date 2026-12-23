/* armcc 5.04 b82 matched TU. */
/* FUN_0047fd1c (0x47FD1C): moves, updates its collider and counts its blink. Written from the game's code. */
#include "global.h"

struct Unk47FD1C;
typedef void (*Unk47FD1CActionFunc)(struct Unk47FD1C* self, PlayState* play);

typedef struct Unk47FD1C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA9C];
    /* 0xC94 */ Unk47FD1CActionFunc actionFunc;
    /* 0xC98 */ char unk_C98[0xC];
    /* 0xCA4 */ s16 blinkTimer;
    /* 0xCA6 */ s16 eyeIndex;
    /* 0xCA8 */ ColliderCylinder collider;
} Unk47FD1C;

extern "C" {

void FUN_0047fd1c(Unk47FD1C* self, PlayState* play) {
    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 25.0f, 12.0f, 0.0f, 29);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    self->actor.focus.rot.y = self->actor.shape.rot.y;
    if (DECR(self->blinkTimer) == 0) {
        self->eyeIndex++;
        if (self->eyeIndex > 1) {
            self->eyeIndex = 0;
            self->blinkTimer = FUN_001f7488(30, 30);
        }
    }
}
}
