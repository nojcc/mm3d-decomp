/* armcc 5.04 b82 matched TU. */
/* FUN_002cc53c (0x2CC53C): sets the function at +0x20C to FUN_0054b5a0 when the byte at +0x4D6 is set. FUN_002d1374
 * (0x2D1374): sets the function at +0x288 to FUN_00311b44 when the byte at +0x2B4 is set. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk2CC53C {
    /* 0x000 */ char unk_000[0x20C];
    /* 0x20C */ void (*unk_20C)(void);
    /* 0x210 */ char unk_210[0x2C6];
    /* 0x4D6 */ u8 unk_4D6;
} Unk2CC53C;

typedef struct Unk2D1374 {
    /* 0x000 */ char unk_000[0x288];
    /* 0x288 */ void (*unk_288)(void);
    /* 0x28C */ char unk_28C[0x28];
    /* 0x2B4 */ u8 unk_2B4;
} Unk2D1374;

extern "C" {

void FUN_0054b5a0(void); // 0x54B5A0, not read yet

void FUN_002cc53c(Unk2CC53C* self) {
    if (self->unk_4D6) {
        self->unk_20C = FUN_0054b5a0;
    }
}

void FUN_00311b44(void); // 0x311B44, not read yet

void FUN_002d1374(Unk2D1374* self) {
    if (self->unk_2B4) {
        self->unk_288 = FUN_00311b44;
    }
}
}
