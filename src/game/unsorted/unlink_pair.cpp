/* FUN_00217498 (0x217498): for two objects whose classes have no header, each optional, clears the first's pointer
 * at +8 and bit 2 of its byte at +0x11, and the second's pointers at +0x1C and +0x24 and bit 2 of its byte at +0x16
 * (0x204430 calls it, and 0x3E5698 three times with pairs of an actor's fields; the candidate list's En_Bomjima
 * counterpart is not it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk217498A {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ void* unk_08;
    /* 0x0C */ char unk_0C[0x5];
    /* 0x11 */ u8 unk_11;
};

struct Unk217498B {
    /* 0x00 */ char unk_00[0x16];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ char unk_17[0x5];
    /* 0x1C */ void* unk_1C;
    /* 0x20 */ char unk_20[0x4];
    /* 0x24 */ void* unk_24;
};

extern "C" void FUN_00217498(Unk217498A* a, Unk217498B* b) {
    if (a != NULL) {
        a->unk_08 = NULL;
        a->unk_11 &= ~2;
    }
    if (b != NULL) {
        b->unk_1C = NULL;
        b->unk_24 = NULL;
        b->unk_16 &= ~2;
    }
}
