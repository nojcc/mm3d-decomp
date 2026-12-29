/* FUN_005f8074 (0x5F8074): whether a layout's UI animation player (+0x224) is playing its animation at +0x234; the
 * Ocarina screen asks it of its listLayout, whose class has no header. Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

typedef struct Unk5F8074 {
    /* 0x000 */ char unk_000[0x224];
    /* 0x224 */ UiAnimPlayer* animPlayer;
    /* 0x228 */ char unk_228[0xC];
    /* 0x234 */ UiAnim* anim;
} Unk5F8074;

extern "C" bool FUN_005f8074(Unk5F8074* self) {
    return self->animPlayer->anim == self->anim && self->animPlayer->playing;
}
