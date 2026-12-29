/* FUN_00610cc8 (0x610CC8): whether the player at +0x170 of an object whose class has no header has no animation, or
 * has the animation at +0x178 and is not playing (callers 0x59B3EC MainScreen_Draw and 0x59BD80). Written from
 * the game's code: no zeldaret counterpart. FUN_00611208 (0x611208), on the same layout, returns whether the player
 * exists and has the animation at +0x178 (callers 0x5A58E8 and 0x5A6CB0). FUN_00610c9c (0x610C9C) returns whether the
 * player has the animation at +0x178 and is playing (caller 0x59B53C). */
#include "global.h"

struct Unk610CC8 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ UiAnimPlayer* unk_170;
    /* 0x174 */ char unk_174[0x4];
    /* 0x178 */ UiAnim* unk_178;
};

extern "C" bool FUN_00610cc8(Unk610CC8* self) {
    return (self->unk_170->anim == NULL) || ((self->unk_170->anim == self->unk_178) && !self->unk_170->playing);
}

extern "C" bool FUN_00611208(Unk610CC8* self) {
    return (self->unk_170 != NULL) && (self->unk_170->anim == self->unk_178);
}

extern "C" bool FUN_00610c9c(Unk610CC8* self) {
    return (self->unk_170->anim == self->unk_178) && self->unk_170->playing;
}
