/* armcc 5.04 b82 matched TU. */
/* FUN_0059dc4c and FUN_0059dc8c (0x59DC4C, 0x59DC8C): copy four words into +0x180 and +0x190 of the object at
 * +0x24C4 of their first argument; FUN_003c1da4 calls both. Written from the game's code. */
#include "global.h"

typedef struct Unk59DC4CWords {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
    /* 0xC */ u32 unk_C;
} Unk59DC4CWords;

typedef struct Unk59DC4CSub {
    /* 0x000 */ char unk_000[0x180];
    /* 0x180 */ Unk59DC4CWords unk_180;
    /* 0x190 */ Unk59DC4CWords unk_190;
} Unk59DC4CSub;

typedef struct Unk59DC4C {
    /* 0x0000 */ char unk_0000[0x24C4];
    /* 0x24C4 */ Unk59DC4CSub* unk_24C4;
} Unk59DC4C;

extern "C" {

void FUN_0059dc4c(Unk59DC4C* self, Unk59DC4CWords* src) {
    Unk59DC4CSub* sub = self->unk_24C4;

    sub->unk_180.unk_0 = src->unk_0;
    sub->unk_180.unk_4 = src->unk_4;
    sub->unk_180.unk_8 = src->unk_8;
    sub->unk_180.unk_C = src->unk_C;
}

void FUN_0059dc8c(Unk59DC4C* self, Unk59DC4CWords* src) {
    Unk59DC4CSub* sub = self->unk_24C4;

    sub->unk_190.unk_0 = src->unk_0;
    sub->unk_190.unk_4 = src->unk_4;
    sub->unk_190.unk_8 = src->unk_8;
    sub->unk_190.unk_C = src->unk_C;
}
}
