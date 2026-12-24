// An actor whose type is not known, as far as FUN_0037837c and FUN_00411e94 read it.
#ifndef MM3D_UNK_37837C_H
#define MM3D_UNK_37837C_H

#include "global.h"

struct Unk37837C;

typedef void (*Unk37837CFunc)(struct Unk37837C* self, PlayState* play);

struct Unk37837C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11E8];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x16];
    /* 0x13FA */ s16 timer;
    /* 0x13FC */ char unk_13FC[0x28];
    /* 0x1424 */ Unk37837CFunc actionFunc;
}; // size = 0x1428

#endif
