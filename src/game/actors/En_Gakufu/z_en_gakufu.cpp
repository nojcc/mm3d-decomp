/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gakufu/z_en_gakufu.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * EnGakufu_DisplayOnTimer stores FUN_004260b4, mm's EnGakufu_Draw.
 * FUN_00426240 is mm's EnGakufu_Update by the update slot of the actor's profile (0x676338). */
#include "game/actors/En_Gakufu/z_en_gakufu.h"

extern "C" {

void FUN_004260b4(Actor* thisx, PlayState* play); // 0x4260B4, mm's EnGakufu_Draw
void EnGakufu_WaitForTimer(EnGakufu* self, PlayState* play);

void EnGakufu_DisplayOnTimer(EnGakufu* self, PlayState* play) {
    if (self->actor.home.rot.x > 0) {
        self->actor.draw = FUN_004260b4;
        self->actor.home.rot.x--;
    } else {
        self->actor.draw = NULL;
        self->actor.home.rot.x = 0;
        self->actionFunc = EnGakufu_WaitForTimer;
    }
}

void EnGakufu_WaitForTimer(EnGakufu* self, PlayState* play) {
    if (self->actor.home.rot.x > 0) {
        EnGakufu_ProcessNotes(self);
        self->actionFunc = EnGakufu_DisplayOnTimer;
    }
}

#ifdef NON_MATCHING
// 45 words off: the game's unrolled fill loop keeps more addresses live (r9 and sl too) and takes the empty-song path
// with movle; armcc's frame is two registers smaller. MM3D compares the button count signed (mm through a u8 cast)
// and has no `if (1) {}`.
void EnGakufu_ProcessNotes(EnGakufu* self) {
    OcarinaStaff* playbackStaff;
    u8* ocarinaSongButtons;
    s32 songNumButtons;
    s32 i;
    s32 songIndex;

    FUN_004bda38();
    AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_DEFAULT);
    FUN_004e52e4((1 << self->songIndex) | 0x80000000);
    playbackStaff = FUN_001cf240();
    playbackStaff->pos = 0;
    playbackStaff->state = 0xFF;
    AudioOcarina_SetInstrument(OCARINA_INSTRUMENT_OFF);

    songIndex = self->songIndex;
    ocarinaSongButtons = gOcarinaSongButtons[songIndex];

    songNumButtons = gOcarinaSongButtons[self->songIndex][0];

    for (i = 0; i < songNumButtons; i++) {
        self->buttonIndex[i] = ocarinaSongButtons[1 + i];
    }

    for (; i < ARRAY_COUNT(self->buttonIndex); i++) {
        self->buttonIndex[i] = OCARINA_BTN_INVALID;
    }
}
#endif

void FUN_00426240(Actor* thisx, PlayState* play) {
    EnGakufu* self = (EnGakufu*)thisx;

    self->actionFunc(self, play);
}
}
