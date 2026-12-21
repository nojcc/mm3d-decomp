/* armcc 5.04 b82 matched TU. */
/* Small functions around 0x608000, used by the UI screens at 0x5B6FC0, 0x5B93C0 and 0x612E00. No assert
 * string names the file, so the name is a placeholder, and each function is FUN_ until a caller or a table
 * names it. FUN_00608c54 lists every case below 8 so armcc builds the game's jump table. */
#include "global.h"

struct Unk608BE0 {
    /* 0x000 */ char unk_000[0xB8];
    /* 0x0B8 */ s32 unk_0B8[16];
    /* 0x0F8 */ char unk_0F8[0x100];
    /* 0x1F8 */ u32 unk_1F8;
    /* 0x1FC */ u32 unk_1FC;
};

extern "C" {

void FUN_00608be0(Unk608BE0* self) {
    s32 i;

    for (i = 0; i < 16; i++) {
        self->unk_0B8[i] = 0x7FFFFFFF;
    }
    self->unk_1F8 = 0;
    self->unk_1FC = 0;
}

s32 FUN_00608c54(s32 arg0) {
    switch (arg0) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 6:
            return 47;
        case 2:
        case 7:
            return 45;
        case 5:
            return 46;
        default:
            return 47;
    }
}

s32 FUN_00608cb4(s32 arg0) {
    switch (arg0) {
        case 1:
            return 2;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            return 1;
        default:
            return 0;
    }
}
}
