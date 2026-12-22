/* armcc 5.04 b82 matched TU. */
/* FUN_005acd10 (0x5ACD10): calls FUN_005b3ae0, then returns whether the byte at +8 of the object at +0x25C is 0.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk5ACD10Obj {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
} Unk5ACD10Obj;

typedef struct Unk5ACD10 {
    /* 0x0 */ char unk_0[0x25C];
    /* 0x25C */ Unk5ACD10Obj* unk_25C;
} Unk5ACD10;

extern "C" {

void FUN_005b3ae0(Unk5ACD10* self); // 0x5B3AE0

s32 FUN_005acd10(Unk5ACD10* self) {
    FUN_005b3ae0(self);
    return self->unk_25C->unk_8 == 0;
}
}
