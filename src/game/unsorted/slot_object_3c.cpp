/* armcc 5.04 b82 matched TU. */
/* FUN_005f17ec (0x5F17EC): the address +0x3C into the object in slot N of the pointer array at +0x1AC. FUN_005f7dc8
 * (0x5F7DC8): the address +0x3C into the object in slot N of the pointer array at +0x1E8. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5F17ECObj {
    /* 0x0 */ char unk_0[0x3C];
    /* 0x3C */ u32 unk_3C;
} Unk5F17ECObj;

typedef struct Unk5F17EC {
    /* 0x0 */ char unk_0[0x1AC];
    /* 0x1AC */ Unk5F17ECObj* unk_1AC[1];
} Unk5F17EC;

typedef struct Unk5F7DC8Obj {
    /* 0x0 */ char unk_0[0x3C];
    /* 0x3C */ u32 unk_3C;
} Unk5F7DC8Obj;

typedef struct Unk5F7DC8 {
    /* 0x0 */ char unk_0[0x1E8];
    /* 0x1E8 */ Unk5F7DC8Obj* unk_1E8[1];
} Unk5F7DC8;

extern "C" {

u32* FUN_005f17ec(Unk5F17EC* self, s32 index) {
    return &self->unk_1AC[index]->unk_3C;
}

u32* FUN_005f7dc8(Unk5F7DC8* self, s32 index) {
    return &self->unk_1E8[index]->unk_3C;
}
}
