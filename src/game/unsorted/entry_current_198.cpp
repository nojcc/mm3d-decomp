/* FUN_005f5370 (0x5F5370): whether the player at +0x198 of an object whose class has no header has one of the
 * animations at +0x1B8 or +0x1C0 and is playing (callers 0x5A7814 and 0x5A7D00 OcarinaScreen_Update). Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5F5370 {
    /* 0x000 */ char unk_000[0x198];
    /* 0x198 */ UiAnimPlayer* unk_198;
    /* 0x19C */ char unk_19C[0x1C];
    /* 0x1B8 */ UiAnim* unk_1B8;
    /* 0x1BC */ char unk_1BC[0x4];
    /* 0x1C0 */ UiAnim* unk_1C0;
};

extern "C" bool FUN_005f5370(Unk5F5370* self) {
    UiAnimPlayer* entry = self->unk_198; // all three tests are of this entry

    return ((entry->anim == self->unk_1B8) || (entry->anim == self->unk_1C0)) && entry->playing;
}
