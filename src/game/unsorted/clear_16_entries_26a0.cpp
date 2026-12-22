/* armcc 5.04 b82 matched TU. */
/* FUN_00138dd0 (0x138DD0): clears the first byte of its sixteen entries from +0x26A0. Written from the game's code. */
#include "global.h"

typedef struct Unk138DD0Entry {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01[0x13];
} Unk138DD0Entry; // size = 0x14

struct Unk138DD0Entries {
    Unk138DD0Entry v[16];
    void Clear() {
        for (s32 i = 0; i < 16; i++) {
            v[i].unk_00 = 0;
        }
    }
};

typedef struct Unk138DD0 {
    /* 0x0000 */ char unk_0000[0x26A0];
    /* 0x26A0 */ Unk138DD0Entries entries;
} Unk138DD0;

extern "C" {

void FUN_00138dd0(Unk138DD0* self) {
    self->entries.Clear();
}
}
