/* armcc 5.04 b82 matched TU. */
/* FUN_003631d4 (0x3631D4): draws the skeleton while a flag is set, and the layout. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

typedef struct Unk3631D4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x60];
    /* 0x2E8 */ u8 unk_2E8;
    /* 0x2E9 */ char unk_2E9[0x3A3];
    /* 0x68C */ UiLayout* layout;
} Unk3631D4;

extern "C" {

void FUN_003631d4(Actor* thisx, PlayState* play) {
    Unk3631D4* self = (Unk3631D4*)thisx;

    if (self->unk_2E8) {
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00535a48, FUN_005341b8, thisx, 0);
    }
    if (self->layout != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->layout, 1, 1);
    }
}
}
