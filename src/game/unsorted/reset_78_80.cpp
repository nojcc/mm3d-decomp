/* armcc 5.04 b82 matched TU. */
/* FUN_001cc690 (0x1CC690): clears the bytes at +0x80 and +0x78 and the word at +0x7C, then sets the byte at +0x5,
 * in the game's store order (callers 0x1C41DC, 0x5D9F08, 0x60D740). Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1CC690 {
    /* 0x00 */ char unk_00[0x5];
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ char unk_06[0x72];
    /* 0x78 */ u8 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ u8 unk_80;
} Unk1CC690;

extern "C" void FUN_001cc690(Unk1CC690* self) {
    self->unk_80 = 0;
    self->unk_78 = 0;
    self->unk_7C = 0;
    self->unk_05 = 1;
}
