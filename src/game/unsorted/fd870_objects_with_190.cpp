/* armcc 5.04 b82 matched TU. */
/* FUN_005fb1c4 (0x5FB1C4): FUN_005fd870's object with the vtable at 0x63C6D8: clears its fields and sets the
 * halfword at +0x190 to 10. FUN_006024d8 (0x6024D8): FUN_005fd870's object with the vtable at 0x63CCAC: clears its
 * 14 words. Written from the game's code. */
#include "global.h"

typedef struct Unk5FB1C4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x16C];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ char unk_17C[0x8];
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ u16 unk_190;
    /* 0x192 */ u8 unk_192;
    /* 0x193 */ char unk_193[0x1];
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 unk_198;
} Unk5FB1C4;

typedef struct Unk6024D8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x16C];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 unk_1A4;
} Unk6024D8;

extern "C" {

void FUN_005fb1c4(void) {
    Unk5FB1C4* self = (Unk5FB1C4*)FUN_005fd870();

    self->unk_170 = 0;
    self->unk_174 = 0;
    self->unk_178 = 0;
    self->unk_184 = 0;
    self->unk_188 = 0;
    self->unk_18C = 0;
    self->unk_190 = 10;
    self->unk_192 = 0;
    self->vtable = &D_0063C6D8;
    self->unk_194 = 0;
    self->unk_198 = 0;
}

void FUN_006024d8(void) {
    Unk6024D8* self = (Unk6024D8*)FUN_005fd870();

    self->vtable = &D_0063CCAC;
    self->unk_170 = 0;
    self->unk_174 = 0;
    self->unk_178 = 0;
    self->unk_17C = 0;
    self->unk_180 = 0;
    self->unk_184 = 0;
    self->unk_188 = 0;
    self->unk_18C = 0;
    self->unk_190 = 0;
    self->unk_194 = 0;
    self->unk_198 = 0;
    self->unk_19C = 0;
    self->unk_1A0 = 0;
    self->unk_1A4 = 0;
}
}
