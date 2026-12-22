/* armcc 5.04 b82 matched TU. */
/* FUN_0018ac84 (0x18AC84): returns the signed byte at +0x65 of the object at +0x2628 of its argument. Play_Update is
 * among its callers, and in the PlayState that offset is csCtx+0x265. Written from the game's code. */
#include "global.h"

typedef struct Unk18AC84Sub {
    /* 0x00 */ char unk_00[0x65];
    /* 0x65 */ s8 unk_65;
} Unk18AC84Sub;

typedef struct Unk18AC84 {
    /* 0x0000 */ char unk_0000[0x2628];
    /* 0x2628 */ Unk18AC84Sub unk_2628;
} Unk18AC84;

extern "C" {

s8 FUN_0018ac84(Unk18AC84* self) {
    Unk18AC84Sub* sub = &self->unk_2628;

    return sub->unk_65;
}
}
