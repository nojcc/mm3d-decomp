// An actor that bubbles and follows cutscene cues: FUN_002cf530, FUN_0038240c, FUN_002cf5b0 and FUN_0038250c take
// it. Which actor it is is not known.
#ifndef MM3D_UNK_2CF530_H
#define MM3D_UNK_2CF530_H

#include "global.h"

struct Unk2CF530;

typedef void (*Unk2CF530ActionFunc)(struct Unk2CF530*, PlayState*);

typedef struct Unk2CF530 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x504];
    /* 0x6FC */ s16 unk_6FC;
    /* 0x6FE */ char unk_6FE[0x6];
    /* 0x704 */ u16 cueType;
    /* 0x706 */ char unk_706[0x6];
    /* 0x70C */ Unk2CF530ActionFunc actionFunc;
} Unk2CF530;

extern "C" {
void FUN_002cf530(Unk2CF530* self, PlayState* play); // 0x2CF530
void FUN_0030ec4c(Unk2CF530* self, PlayState* play); // 0x30EC4C, not read yet
void FUN_0057ac2c(Unk2CF530* self, PlayState* play); // 0x57AC2C, not read yet
}

#endif
