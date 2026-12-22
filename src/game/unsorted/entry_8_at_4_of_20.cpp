/* armcc 5.04 b82 matched TU. */
/* FUN_00618310 (0x618310): the first word of entry N (8 bytes each) at +4 of the object at +0x20. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk618310Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
} Unk618310Entry;

typedef struct Unk618310Obj {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ Unk618310Entry entries[1];
} Unk618310Obj;

typedef struct Unk618310 {
    /* 0x0 */ char unk_0[0x20];
    /* 0x20 */ Unk618310Obj* unk_20;
} Unk618310;

extern "C" {

u32 FUN_00618310(Unk618310* self, s32 index) {
    return self->unk_20->entries[index].unk_0;
}
}
