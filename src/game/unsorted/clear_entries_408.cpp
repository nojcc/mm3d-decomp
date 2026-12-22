/* armcc 5.04 b82 matched TU. */
/* FUN_001112bc (0x1112BC): runs FUN_001332c0 on the three 0x408-byte entries at +4 and on the one at +8, then clears
 * +0xC. Written from the game's code. */
#include "global.h"

typedef struct Unk1112BCEntry {
    /* 0x000 */ char unk_000[0x408];
} Unk1112BCEntry;

typedef struct Unk1112BC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk1112BCEntry* entries;
    /* 0x8 */ Unk1112BCEntry* unk_8;
    /* 0xC */ u32 unk_C;
} Unk1112BC;

extern "C" {

void FUN_001332c0(char* self); // 0x1332C0

void FUN_001112bc(Unk1112BC* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        FUN_001332c0((char*)&self->entries[i]);
    }
    FUN_001332c0((char*)self->unk_8);
    self->unk_C = 0;
}
}
