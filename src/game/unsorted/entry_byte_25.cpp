/* armcc 5.04 b82 matched TU. */
/* FUN_001460b0 (0x1460B0): the signed byte at +0x5 of the 8-byte entry [index] of the data its object points to
 * (+0x0), the entries taken to start at +0x20 (the game adds 0x25; where the entries begin is not known). Callers
 * 0x132408, 0x5E495C and 0x5EA6EC. Written from the game's code: no zeldaret counterpart. No assert string names the
 * file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1460B0Entry {
    /* 0x0 */ char unk_0[0x5];
    /* 0x5 */ s8 unk_5;
    /* 0x6 */ char unk_6[0x2];
} Unk1460B0Entry; // size = 0x8

typedef struct Unk1460B0Data {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ Unk1460B0Entry entries[1];
} Unk1460B0Data;

typedef struct Unk1460B0 {
    /* 0x0 */ Unk1460B0Data* data;
} Unk1460B0;

extern "C" s32 FUN_001460b0(Unk1460B0* self, s32 index) {
    return self->data->entries[index].unk_5;
}
