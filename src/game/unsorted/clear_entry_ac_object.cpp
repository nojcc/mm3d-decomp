/* armcc 5.04 b82 matched TU. */
/* FUN_001f4fb0 (0x1F4FB0): calls FUN_001fc314, clears the halfword at +4 of entry i (0xAC bytes each) and frees its
 * request at +0x10. Written from the game's code. */
#include "grezzo/class_00639d78.h"

typedef struct Unk1F4FB0Entry {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ char unk_06[0xA];
    /* 0x10 */ Unk639D78* request;
    /* 0x14 */ char unk_14[0x98];
} Unk1F4FB0Entry;

typedef struct Unk1F4FB0 {
    /* 0x0 */ Unk1F4FB0Entry entries[1];
} Unk1F4FB0;

extern "C" {

void FUN_001fc314(Unk1F4FB0* self, s32 i); // 0x1FC314

void FUN_001f4fb0(Unk1F4FB0* self, s32 i) {
    Unk1F4FB0Entry* entry;

    FUN_001fc314(self, i);
    entry = &self->entries[i];
    entry->unk_04 = 0;
    if (entry->request != NULL) {
        FUN_001de154(entry->request);
        entry->request = NULL;
    }
}
}
