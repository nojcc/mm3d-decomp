/* armcc 5.04 b82 matched TU. */
/* FUN_003cd258 (0x3CD258): draws the actor while its object's slot is the one it keeps. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk3CD258 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2];
    /* 0x1FA */ s8 objectSlot;
    /* 0x1FB */ char unk_1FB[0x3];
    /* 0x1FE */ u8 unk_1FE;
    /* 0x1FF */ char unk_1FF[0x11];
    /* 0x210 */ SkelAnime skel;
    /* 0x29C */ char unk_29C[0x1A4];
    /* 0x440 */ char unk_440[4];
} Unk3CD258;

extern "C" {

void FUN_003cd258(Unk3CD258* self, PlayState* play) {
    if (self->actor.objectSlot == self->objectSlot) {
        SkelAnime_DrawOpa(&self->skel, &self->actor.modelMtx, (void*)FUN_0026b748, NULL, &self->actor, 0);
        if (self->unk_1FE != 0) {
            FUN_0024aacc(play, self->unk_1FE, &self->actor.modelMtx, self->unk_440);
        }
    }
}

#ifdef NON_MATCHING
// Turns limb 1 by the actor's yaw, as mm's EnDoor_OverrideLimbDraw does. 7 words off: the second
// row's loads (0x26B7B0).
s32 FUN_0026b748(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    if (limbIndex == 1) {
        Mtx_RotateZS(mtx, thisx->world.rot.y, MTXMODE_APPLY);
    }
    return false;
}
#endif
}
