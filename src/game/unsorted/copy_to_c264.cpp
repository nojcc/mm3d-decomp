/* armcc 5.04 b82 matched TU. */
/* FUN_0046921c (0x46921C): copies the byte at +6 and the halfwords at +2 and +4 of its third argument to +0xC264,
 * +0xC2BC and +0xC2BE of its second, and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk46921CSrc {
    /* 0x0 */ char unk_0[0x2];
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ u16 unk_4;
    /* 0x6 */ u8 unk_6;
} Unk46921CSrc;

typedef struct Unk46921C {
    /* 0x0 */ char unk_0[0xC264];
    /* 0xC264 */ u8 unk_C264;
    /* 0xC265 */ char unk_C265[0x57];
    /* 0xC2BC */ u16 unk_C2BC;
    /* 0xC2BE */ u16 unk_C2BE;
} Unk46921C;

extern "C" {

s32 FUN_0046921c(void* arg0, Unk46921C* self, Unk46921CSrc* src) {
    self->unk_C264 = src->unk_6;
    self->unk_C2BC = src->unk_2;
    self->unk_C2BE = src->unk_4;
    return 1;
}
}
