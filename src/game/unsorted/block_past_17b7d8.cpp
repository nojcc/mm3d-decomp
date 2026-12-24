/* armcc 5.04 b82 matched TU. */
/* FUN_00164bf8 (0x164BF8): returns the block after what FUN_0017b7d8 makes. Written from the game's code. */
#include "global.h"

typedef struct Unk164BF8 {
    /* 0x000 */ char unk_000[0x69D];
    /* 0x69D */ u8 unk_69D;
    /* 0x69E */ char unk_69E[0x26];
    /* 0x6C4 */ char unk_6C4[4];
    /* 0x6C8 */ char unk_6C8[0x5C];
    /* 0x724 */ char unk_724[4];
} Unk164BF8;

extern "C" {

extern const char D_00630CB9[];

char* FUN_00164bf8(Unk164BF8* self) {
    return FUN_0017b7d8(self->unk_724, self->unk_6C4, D_00630CB9, 6, 0, self->unk_69D ? 69 : 63) + 16;
}
}
