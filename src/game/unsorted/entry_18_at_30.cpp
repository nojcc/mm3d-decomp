/* armcc 5.04 b82 matched TU. */
/* FUN_0015abf8 (0x15ABF8): the word at +0xC of entry N (0x18 bytes each) of the array at +0x30. FUN_0015ac08
 * (0x15AC08): the word at +0x4 of entry N (0x18 bytes each) of the array at +0x30. FUN_0015ac90 (0x15AC90): the
 * halfword at +0x2 of entry N (0x18 bytes each) of the array at +0x30. FUN_00146470 (0x146470): bit 0 of the byte at
 * +0x14 of entry N (0x18 bytes each) of the array at +0x30. Written from the game's code. */
#include "global.h"

typedef struct Unk15ABF8Entry {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u32 value;
    /* 0x10 */ char unk_10[0x8];
} Unk15ABF8Entry;

typedef struct Unk15ABF8 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ Unk15ABF8Entry entries[1];
} Unk15ABF8;

typedef struct Unk15AC08Entry {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u32 value;
    /* 0x08 */ char unk_8[0x10];
} Unk15AC08Entry;

typedef struct Unk15AC08 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ Unk15AC08Entry entries[1];
} Unk15AC08;

typedef struct Unk15AC90Entry {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 value;
    /* 0x04 */ char unk_4[0x14];
} Unk15AC90Entry;

typedef struct Unk15AC90 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ Unk15AC90Entry entries[1];
} Unk15AC90;

typedef struct Unk146470Entry {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ char unk_15[0x3];
} Unk146470Entry;

typedef struct Unk146470 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ Unk146470Entry entries[1];
} Unk146470;

extern "C" {

u32 FUN_0015abf8(Unk15ABF8* self, s32 index) {
    return self->entries[index].value;
}

u32 FUN_0015ac08(Unk15AC08* self, s32 index) {
    return self->entries[index].value;
}

u16 FUN_0015ac90(Unk15AC90* self, s32 index) {
    return self->entries[index].value;
}

u32 FUN_00146470(Unk146470* self, s32 index) {
    return self->entries[index].unk_14 & 1;
}
}
