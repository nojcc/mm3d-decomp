// The floating actor whose action functions are 0x24F320, 0x53C7F8 and 0x570D80. Which actor it is is not known.
#ifndef MM3D_UNK_2C315C_H
#define MM3D_UNK_2C315C_H

#include "global.h"

typedef void (*Unk2C315CFunc)(Unk2C315C* self, PlayState* play);
struct Unk2C315C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk2C315CFunc actionFunc;
    /* 0x288 */ char unk_288[5];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ s16 unk_28E;
}; // size = 0x290

extern "C" void FUN_002c315c(Unk2C315C* self); // 0x2C315C

#endif
