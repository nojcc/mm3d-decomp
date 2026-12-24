/* armcc 5.04 b82 matched TU. */
/* FUN_005ed1a4 (0x5ED1A4): sets the text's size to 0x20000 or 0x30000 and passes it to its two parts. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk5ED1A4 {
    /* 0x0000 */ char unk_0000[0xE4];
    /* 0x00E4 */ char unk_00E4[4];
    /* 0x00E8 */ char unk_00E8[0xC8C];
    /* 0x0D74 */ char unk_0D74[4];
    /* 0x0D78 */ char unk_0D78[0xCCC];
    /* 0x1A44 */ s32 unk_1A44;
} Unk5ED1A4;

extern "C" {

void FUN_005ed1a4(Unk5ED1A4* self, s32 size) {
    if (size != 0x20000 && size != 0x30000) {
        size = 0x20000;
    }
    self->unk_1A44 = size;
    FUN_005ed700(self);
    FUN_005ed380(self);
    FUN_005e52e8((struct Unk5E52E8*)self->unk_00E4, size);
    FUN_005e52e8((struct Unk5E52E8*)self->unk_0D74, size);
}
}
