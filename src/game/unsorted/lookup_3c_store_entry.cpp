/* armcc 5.04 b82 matched TU. */
/* FUN_001bd80c (0x1BD80C): looks up its argument with FUN_001c67b8 in the object at +0x3C and, when found, stores the
 * entry's first word and FUN_001c6798's value for it in its output and returns 1; otherwise 0. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk1BD80CEntry {
    /* 0x0 */ u32 unk_0;
} Unk1BD80CEntry;

typedef struct Unk1BD80C {
    /* 0x0 */ char unk_0[0x3C];
    /* 0x3C */ void* unk_3C;
} Unk1BD80C;

extern "C" {

Unk1BD80CEntry* FUN_001c67b8(void* p, void* key); // 0x1C67B8
u32 FUN_001c6798(Unk1BD80CEntry* entry);          // 0x1C6798

s32 FUN_001bd80c(Unk1BD80C* self, void* key, u32* out) {
    Unk1BD80CEntry* entry = FUN_001c67b8(self->unk_3C, key);

    if (entry == NULL) {
        return 0;
    }
    out[0] = entry->unk_0;
    out[1] = FUN_001c6798(entry);
    return 1;
}
}
