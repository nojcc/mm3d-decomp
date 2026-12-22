/* armcc 5.04 b82 matched TU. */
/* FUN_004a4860 (0x4A4860): reads its path and keeps its points and their count. Written from the game's code. */
#include "global.h"

typedef struct Unk4A4860 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ u8 unk_1F8;
    /* 0x1F9 */ char unk_1F9[0x1];
    /* 0x1FA */ u8 count;
    /* 0x1FB */ char unk_1FB[0x1];
    /* 0x1FC */ Vec3s* points;
} Unk4A4860;

extern "C" {

void FUN_004a4860(Actor* thisx, PlayState* play) {
    Unk4A4860* self = (Unk4A4860*)thisx;
    Path* path;
    s32 index;

    self->unk_1F8 = 0;
    index = (thisx->params >> 8) & 0xFF;
    thisx->params &= 0xFF;
    thisx->unk_020[0] |= 2;
    path = &play->setupPathList[index];
    self->points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    self->count = path->count;
}
}
