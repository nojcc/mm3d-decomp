/* armcc 5.04 b82 matched TU. */
/* FUN_001991a0 (0x1991A0): the first word of entry N (12 bytes each) at +0xC of the object at +4 when the byte at +0xC
 * is set, else 0. Written from the game's code. */
#include "global.h"

typedef struct Unk1991A0Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ char unk_4[0x8];
} Unk1991A0Entry;

typedef struct Unk1991A0Obj {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ Unk1991A0Entry entries[1];
} Unk1991A0Obj;

typedef struct Unk1991A0 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk1991A0Obj* unk_4;
    /* 0x8 */ char unk_8[0x4];
    /* 0xC */ u8 unk_C;
} Unk1991A0;

extern "C" {

u32 FUN_001991a0(Unk1991A0* self, s32 index) {
    if (!self->unk_C) {
        return 0;
    }
    return self->unk_4->entries[index].unk_0;
}
}
