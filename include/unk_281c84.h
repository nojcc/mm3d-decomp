// An actor whose type is not known, as far as FUN_00281c84 and FUN_00380d54 read it.
#ifndef MM3D_UNK_281C84_H
#define MM3D_UNK_281C84_H

#include "global.h"

struct Unk281C84;

typedef void (*Unk281C84Func)(struct Unk281C84* self, PlayState* play);

struct Unk281C84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1A];
    /* 0x212 */ s16 timer;
    /* 0x214 */ char unk_214[0xC];
    /* 0x220 */ Unk281C84Func actionFunc;
    /* 0x224 */ char unk_224[0x5FC];
    /* 0x820 */ SkelAnime skelAnime;
}; // size = 0x8AC

#endif
