/* armcc 5.04 b82 matched TU. */
/* FUN_0059dc4c and FUN_0059dc8c (0x59DC4C, 0x59DC8C): copy a colour to +0x180 and +0x190 of the object at
 * +0x24C4 of an entry of PlayState's array at +0x11008 (include/unk_60a214.h); FUN_003c1da4 calls both. Written
 * from the game's code.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"
#include "unk_60a214.h"

typedef struct Unk59DC4CSub {
    /* 0x000 */ char unk_000[0x180];
    /* 0x180 */ Color_RGBAf unk_180;
    /* 0x190 */ Color_RGBAf unk_190;
} Unk59DC4CSub;

extern "C" {

void FUN_0059dc4c(Unk60A214* self, const Color_RGBAf* color) {
    Unk59DC4CSub* sub = self->unk_24C4;

    CopyF32(&sub->unk_180.r, &color->r);
    CopyF32(&sub->unk_180.g, &color->g);
    CopyF32(&sub->unk_180.b, &color->b);
    CopyF32(&sub->unk_180.a, &color->a);
}

void FUN_0059dc8c(Unk60A214* self, const Color_RGBAf* color) {
    Unk59DC4CSub* sub = self->unk_24C4;

    CopyF32(&sub->unk_190.r, &color->r);
    CopyF32(&sub->unk_190.g, &color->g);
    CopyF32(&sub->unk_190.b, &color->b);
    CopyF32(&sub->unk_190.a, &color->a);
}
}
