/* armcc 5.04 b82 matched TU. */
/* FUN_00611308 (0x611308): finds which entry of a UI screen holds a button (callers 0x6149A8, 0x614A20 and 0x614B7C).
 * No assert string names the file, so the name is a placeholder. */
#include "global.h"

struct Unk611308Entry {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x28];
}; // size = 0x2C

struct Unk611308 {
    /* 0x000 */ char unk_000[0x188];
    /* 0x188 */ Unk611308Entry entries[8];
    /* 0x2E8 */ char unk_2E8[0xAC];
    /* 0x394 */ void* unk_394;
    /* 0x398 */ void* unk_398;
    /* 0x39C */ void* unk_39C;
};

extern "C" s32 FUN_00611308(Unk611308* self, void* ptr) {
    s32 i;

    if (self->unk_394 == ptr) {
        return 12;
    }
    if (self->unk_398 == ptr) {
        return 13;
    }
    if (self->unk_39C == ptr) {
        return 14;
    }
    for (i = 4; i < 8; i++) {
        if (self->entries[i].unk_00 == ptr) {
            return i;
        }
    }
    return 14;
}
