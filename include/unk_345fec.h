// An actor whose type is not known, as far as FUN_00345fec and FUN_00411fbc read it.
#ifndef MM3D_UNK_345FEC_H
#define MM3D_UNK_345FEC_H

#include "global.h"

struct Unk345FEC;

typedef void (*Unk345FECFunc)(struct Unk345FEC* self, PlayState* play);

struct Unk345FEC {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11E8];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x14];
    /* 0x13F8 */ u16 flags;
    /* 0x13FA */ char unk_13FA[2];
    /* 0x13FC */ s16 yaw;
    /* 0x13FE */ char unk_13FE[2];
    /* 0x1400 */ f32 height;
    /* 0x1404 */ Path* path;
    /* 0x1408 */ s32 waypoint;
    /* 0x140C */ char unk_140C[0x14];
    /* 0x1420 */ Unk345FECFunc unk_1420;
    /* 0x1424 */ Unk345FECFunc actionFunc;
}; // size = 0x1428

#endif
