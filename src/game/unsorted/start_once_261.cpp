/* FUN_005d5b60 (0x5D5B60): unless the byte at +0x261 of an object whose class has no header is set, clears +0x260,
 * sets +0x261 and calls FUN_005d5804 on its member at +0xC with 0 (callers 0x5D83A4 and 0x5D9890). Written from the
 * game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5D5B60 {
    /* 0x000 */ char unk_000[0xC];
    /* 0x00C */ char unk_00C[0x254];
    /* 0x260 */ u8 unk_260;
    /* 0x261 */ u8 unk_261;
};

extern "C" void FUN_005d5804(void* arg0, s32 arg1);

extern "C" void FUN_005d5b60(Unk5D5B60* self) {
    if (!self->unk_261) {
        self->unk_260 = 0;
        self->unk_261 = 1;
        FUN_005d5804(self->unk_00C, 0);
    }
}
