/* armcc 5.04 b82 matched TU. */
/* FUN_004ac7f4 (0x4AC7F4): clears the byte at +0x13C, sets the function at +0x10C to FUN_0014c2a0 and the word after it
 * to 912 (FileSelectScreen_Update calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk4AC7F4 {
    /* 0x000 */ char unk_000[0x10C];
    /* 0x10C */ void (*unk_10C)(void);
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ char unk_114[0x28];
    /* 0x13C */ u8 unk_13C;
} Unk4AC7F4;

extern "C" {

void FUN_0014c2a0(void); // 0x14C2A0, not read yet

void FUN_004ac7f4(Unk4AC7F4* self) {
    self->unk_13C = 0;
    self->unk_10C = FUN_0014c2a0;
    self->unk_110 = 912;
}
}
