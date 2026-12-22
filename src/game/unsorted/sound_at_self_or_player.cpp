/* armcc 5.04 b82 matched TU. */
/* FUN_004390e8 (0x4390E8): plays its sound at the player or at itself, or its sequence, and in the daytime of the first
 * scenes a second sound. Written from the game's code. */
#include "global.h"

typedef struct Unk4390E8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 unk_1F8;
    /* 0x1F9 */ u8 unk_1F9;
    /* 0x1FA */ s16 soundType;
} Unk4390E8;

extern "C" {

void FUN_004390e8(Actor* thisx, PlayState* play) {
    Unk4390E8* self = (Unk4390E8*)thisx;
    if (self->soundType == 0) {
        if (self->unk_1F9 != 0) {
            Actor_PlaySfx_Flagged(thisx, D_00625050[thisx->params]);
        } else {
            Actor_PlaySfx_FlaggedCentered2(thisx, D_00625050[thisx->params]);
        }
    } else if (self->unk_1F8 == 0) {
        self->unk_1F8 = 1;
    } else if (self->soundType == 1) {
        Audio_PlayObjSoundBgm(&thisx->world.pos, thisx->params | 0x1000000);
    }
    if ((gCommonData.save.eventInf[4] & 2) || (gCommonData.save.eventInf[3] & 0x20)) {
        if (play->sceneNum == 0 || play->sceneNum == 69) {
            FUN_00486fdc((s32)&thisx->world.pos, 0x100000E);
        }
    }
}
}
