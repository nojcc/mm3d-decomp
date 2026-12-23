/* armcc 5.04 b82 matched TU. */
/* FUN_004b4aa0 (0x4B4AA0): lands: shakes the screen and moves on. Written from the game's code. */
#include "global.h"

typedef void (*Unk4B4AA0ActionFunc)(struct Unk4B4AA0* self, PlayState* play);

typedef struct Unk4B4AA0 {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ u32 unk_20C;
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ Unk4B4AA0ActionFunc actionFunc;
} Unk4B4AA0;

extern "C" {

void FUN_004b4aa0(Actor* thisx, PlayState* play) {
    Unk4B4AA0* self = (Unk4B4AA0*)thisx;

    if (thisx->world.pos.y >= 0.0f) {
        s16 quakeIndex;

        self->unk_210 = 0.0f;
        self->actionFunc = FUN_00555e70;
        quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), 4);
        if (quakeIndex != 0) {
            Quake_SetSpeed(quakeIndex, 10000);
            Quake_SetPerturbations(quakeIndex, 5, 1, 1, 15);
            Quake_SetDuration(quakeIndex, D_0065E168);
        }
        Audio_PlaySfx_AtPos(&thisx->world.pos, 0x10009CC);
    }
}
}
