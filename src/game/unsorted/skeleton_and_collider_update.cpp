/* armcc 5.04 b82 matched TU. */
/* FUN_004e7794 (0x4E7794): updates the skeleton and its collider. Written from the game's code. */
#include "global.h"

typedef struct Unk4E7794 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x6EC];
    /* 0x974 */ ColliderCylinder collider;
} Unk4E7794;

extern "C" {

void FUN_004e7794(Actor* thisx, PlayState* play2) {
    Unk4E7794* self = (Unk4E7794*)thisx;
    PlayState* play = play2;

    SkelAnime_Update(&self->skelAnime);
    FUN_0020f690(play2, &self->collider.base);
    Collider_UpdateCylinder(thisx, &self->collider);
    FUN_002130a4(play2, &play->colChkCtx, &self->collider.base);
    CollisionCheck_SetAC(play2, &play->colChkCtx, &self->collider.base);
    Actor_SetFocus(thisx, 40.0f);
}
}
