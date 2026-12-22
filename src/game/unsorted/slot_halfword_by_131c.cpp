/* armcc 5.04 b82 matched TU. */
/* FUN_001d9984 (0x1D9984): -1 when FUN_001c12b0 gives 0, else the halfword at +2 of the object in slot N (of the array
 * at +0x10A8), where N is the halfword at +0x131C. Written from the game's code. */
#include "global.h"

typedef struct Unk1D9984Obj {
    /* 0x0 */ char unk_0[0x2];
    /* 0x2 */ u16 unk_2;
} Unk1D9984Obj;

typedef struct Unk1D9984 {
    /* 0x0 */ char unk_0[0x10A8];
    /* 0x10A8 */ Unk1D9984Obj* slots[1];
    /* 0x10AC */ char unk_10AC[0x270];
    /* 0x131C */ u16 index;
} Unk1D9984;

extern "C" {

s32 FUN_001c12b0(void); // 0x1C12B0

s32 FUN_001d9984(Unk1D9984* self) {
    if (FUN_001c12b0() == 0) {
        return -1;
    }
    return self->slots[self->index]->unk_2;
}
}
