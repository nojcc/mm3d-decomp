/* armcc 5.04 b82 matched TU. */
/* FUN_001945e4 (0x1945E4): while the byte at +0xC is set and the slot array at +0x8 exists, puts value in slot index
 * (when index is under the count the pointer at +0x4 holds) and returns what was there, else NULL (callers 0x17CA6C,
 * 0x17CCA0, 0x5D1680). Written from the game's code: no zeldaret counterpart. No assert string names the file, so the
 * name is a placeholder. */
#include "global.h"

typedef struct Unk1945E4 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32* count;
    /* 0x8 */ void** slots;
    /* 0xC */ u8 isActive;
} Unk1945E4;

extern "C" void* FUN_001945e4(Unk1945E4* self, u32 index, void* value) {
    if (self->isActive && (self->slots != NULL) && (index < *self->count)) {
        void* old = self->slots[index];

        self->slots[index] = value;
        return old;
    }
    return NULL;
}
