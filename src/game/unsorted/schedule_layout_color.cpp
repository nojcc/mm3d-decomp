/* FUN_005fbfac (0x5FBFAC): copies the color at +0x4 of an entry into +0x171 of a Bombers' Notebook layout and
 * stores the third argument at +0x500 (ScheduleScreen_FillTable and ScheduleScreen_FillPerson call it; neither
 * class has a header). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk5FBFACSrc {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Color_RGB8 color;
} Unk5FBFACSrc;

typedef struct Unk5FBFAC {
    /* 0x000 */ char unk_000[0x171];
    /* 0x171 */ Color_RGB8 color;
    /* 0x174 */ char unk_174[0x38C];
    /* 0x500 */ s32 unk_500;
} Unk5FBFAC;

extern "C" void FUN_005fbfac(Unk5FBFAC* self, Unk5FBFACSrc* src, s32 arg2) {
    self->color.r = src->color.r;
    self->color.g = src->color.g;
    self->color.b = src->color.b;
    self->unk_500 = arg2;
}
