/* armcc 5.04 b82 matched TU. */
/* Small functions around 0x611000: each finds which slot of a UI screen holds a pointer (callers 0x61473C,
 * 0x6147B4, 0x6148E4, 0x6149A8, 0x614A20 and 0x614B7C). No assert string names the file, so the name is a
 * placeholder, and each function is FUN_ until a caller or a table names it. */
#include "global.h"

struct Unk611230Entry {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ char unk_04[0x2C];
}; // size = 0x30

struct Unk611230 {
    /* 0x000 */ char unk_000[0x17C];
    /* 0x17C */ Unk611230Entry entries[14];
};

extern "C" s32 FUN_00611230(Unk611230* self, void* ptr) {
    s32 i;

    for (i = 0; i < 14; i++) {
        if (self->entries[i].unk_00 == ptr) {
            return i;
        }
    }
    return 13;
}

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
