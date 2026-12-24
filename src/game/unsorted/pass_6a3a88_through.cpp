/* armcc 5.04 b82 matched TU. */
/* FUN_001262e0 (0x1262E0): passes D_006A3A88 through FUN_00144b70 with the word at +0xC3C, or the one at +0xC40,
 * when one is set (LayoutDrawManager_DrawQueue calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk1262E0 {
    /* 0x000 */ char unk_000[0xC3C];
    /* 0xC3C */ u32 unk_C3C;
    /* 0xC40 */ u32 unk_C40;
} Unk1262E0;

extern "C" {

void FUN_001262e0(Unk1262E0* self) {
    u32 value = D_006A3A88;
    u32 arg = self->unk_C3C;

    if (arg != 0 || (arg = self->unk_C40) != 0) {
        value = FUN_00144b70(self, value, arg);
    }
    D_006A3A88 = value;
}
}
