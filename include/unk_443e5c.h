// An actor whose type is not known, as far as FUN_00443e5c and FUN_004ae908 read it.
#ifndef MM3D_UNK_443E5C_H
#define MM3D_UNK_443E5C_H

#include "global.h"

struct Unk443E5C;

typedef void (*Unk443E5CFunc)(struct Unk443E5C* self, PlayState* play);

struct Unk443E5C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[6];
    /* 0x01FE */ s16 timer;
    /* 0x0200 */ char unk_0200[0x4B80];
    /* 0x4D80 */ SkelAnime skelAnime;
    /* 0x4E0C */ char unk_4E0C[0x1018];
    /* 0x5E24 */ Unk443E5CFunc actionFunc;
}; // size = 0x5E28

#endif
