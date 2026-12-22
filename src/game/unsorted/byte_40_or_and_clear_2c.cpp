/* armcc 5.04 b82 matched TU. */
/* FUN_006182cc (0x6182CC): sets the byte at +0x40 to whether it or its second argument is set, and clears the word at
 * +0x2C. Written from the game's code. */
#include "global.h"

typedef struct Unk6182CCBase {
    /* 0x00 */ char unk_00[0x40];
} Unk6182CCBase;

typedef struct Unk6182CC {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ char unk_34[0x10];
    /* 0x44 */ s8 unk_44;
} Unk6182CC;

extern "C" {

void FUN_006182cc(Unk6182CCBase* base, s32 arg) {
    Unk6182CC* self = (Unk6182CC*)((u8*)base - 4);

    self->unk_44 = (arg | self->unk_44) != 0;
    self->unk_30 = 0;
}
}
