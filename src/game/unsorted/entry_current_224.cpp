/* FUN_005f7ff8 (0x5F7FF8): whether the player at +0x224 of an object whose class has no header has the animation at
 * +0x230 and is playing (callers 0x5A763C OcarinaScreen_Draw and 0x5A7D00 OcarinaScreen_Update). Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5F7FF8 {
    /* 0x000 */ char unk_000[0x224];
    /* 0x224 */ UiAnimPlayer* unk_224;
    /* 0x228 */ char unk_228[0x8];
    /* 0x230 */ UiAnim* unk_230;
};

extern "C" bool FUN_005f7ff8(Unk5F7FF8* self) {
    return (self->unk_224->anim == self->unk_230) && self->unk_224->playing;
}
