/* armcc 5.04 b82 matched TU. */
/* FUN_002fb994 (0x2FB994): updates the collider, until the action starts. Written from the game's code. */
#include "global.h"

typedef struct Unk2FB994 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ void* action;
    /* 0x01FC */ char unk_01FC[0x6];
    /* 0x0202 */ u8 unk_0202;
    /* 0x0204 */ u16 timer;
    /* 0x0206 */ char unk_0206[0x54FE];
    /* 0x5704 */ ColliderCylinder collider;
} Unk2FB994;

extern "C" {

void FUN_002fb994(Unk2FB994* self, PlayState* play) {
    FUN_003b8094(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    if (self->timer == 0) {
        self->action = (void*)FUN_002fb054;
        self->unk_0202 = 1;
    }
}
}
