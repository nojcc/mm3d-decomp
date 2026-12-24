/* armcc 5.04 b82 matched TU. */
/* FUN_0060cef0 (0x60CEF0): copies the entry of that id, and returns whether it is there. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk60CEF0Entry {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
} Unk60CEF0Entry;

typedef struct Unk60CEF0 {
    /* 0x00 */ char unk_00[0x3C];
    /* 0x3C */ void* unk_3C;
} Unk60CEF0;

extern "C" {

Unk60CEF0Entry* FUN_0060c6f0(void* self);

s32 FUN_0060cef0(Unk60CEF0* self, u32 id, Unk60CEF0Entry* out) {
    void* block = FUN_00198de0(self->unk_3C, id);
    Unk60CEF0Entry* entry;

    if (block == NULL) {
        return 0;
    }
    entry = FUN_0060c6f0(block);
    if (entry == NULL) {
        return 0;
    }
    out->unk_00 = entry->unk_00;
    out->unk_04 = entry->unk_04;
    out->unk_08 = entry->unk_08;
    out->unk_09 = entry->unk_09;
    return 1;
}
}
