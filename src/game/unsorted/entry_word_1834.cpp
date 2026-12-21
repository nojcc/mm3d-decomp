/* armcc 5.04 b82 matched TU. */
/* FUN_00146398 (0x146398): returns the first word of entry index of the 0x104-byte entries at +0x1834 (callers
 * 0x11D8BC, 0x13429C and 0x143790). The entries may start lower with the word further in: nothing else here shows
 * where they begin. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the
 * name is a placeholder. */
#include "global.h"

typedef struct Unk146398Entry {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ char unk_004[0x100];
} Unk146398Entry; // size = 0x104

typedef struct Unk146398 {
    /* 0x0000 */ char unk_0000[0x1834];
    /* 0x1834 */ Unk146398Entry entries[1];
} Unk146398;

extern "C" s32 FUN_00146398(Unk146398* self, s32 index) {
    return self->entries[index].unk_000;
}
