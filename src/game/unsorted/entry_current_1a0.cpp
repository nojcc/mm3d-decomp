/* FUN_005f3c60 (0x5F3C60): whether the player at +0x1A0 of an object whose class has no header has the animation at
 * +0x1B8 and is playing (callers 0x594570 and 0x599A6C). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5F3C60 {
    /* 0x000 */ char unk_000[0x1A0];
    /* 0x1A0 */ UiAnimPlayer* unk_1A0;
    /* 0x1A4 */ char unk_1A4[0x14];
    /* 0x1B8 */ UiAnim* unk_1B8;
};

extern "C" bool FUN_005f3c60(Unk5F3C60* self) {
    return (self->unk_1A0->anim == self->unk_1B8) && self->unk_1A0->playing;
}
