/* armcc 5.04 b82 matched TU. */
/* FUN_0013bfd0 (0x13BFD0): sets its id to -1 and clears its other fields. Written from the game's code. */
#include "global.h"

typedef struct Unk13BFD0 {
    char unk_00[0x8];
    s16 unk_08;
    char unk_0A[0x2];
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    u8 unk_44;
    char unk_45[0x3];
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s32 unk_5C;
    s32 unk_60;
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    s32 unk_70;
    s32 unk_74;
    s32 unk_78;
} Unk13BFD0;

extern "C" {

void FUN_0013bfd0(Unk13BFD0* self) {
    FUN_00161b7c((LayoutProjectEntry*)self);
    self->unk_08 = -1;
    self->unk_0C = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->unk_48 = 0;
    self->unk_4C = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
    self->unk_24 = 0;
    self->unk_28 = 0;
    self->unk_2C = 0;
    self->unk_30 = 0;
    self->unk_34 = 0;
    self->unk_38 = 0;
    self->unk_3C = 0;
    self->unk_40 = 0;
    self->unk_44 = 0;
    self->unk_50 = 0;
    self->unk_54 = 0;
    self->unk_58 = 0;
    self->unk_5C = 0;
    self->unk_60 = 0;
    self->unk_64 = 0;
    self->unk_68 = 0;
    self->unk_6C = 0;
    self->unk_70 = 0;
    self->unk_74 = 0;
    self->unk_78 = 0;
}
}
