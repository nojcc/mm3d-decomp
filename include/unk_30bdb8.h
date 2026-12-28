// The actor whose action functions 0x30BDB8, 0x4EEBF4 and 0x56DE74 set or are. Which actor it is is not known.
#ifndef MM3D_UNK_30BDB8_H
#define MM3D_UNK_30BDB8_H

#include "global.h"

typedef void (*Unk30BDB8Func)(struct Unk30BDB8*, PlayState*);

typedef struct Unk30BDB8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x970];
    /* 0xB68 */ Unk30BDB8Func actionFunc;
    /* 0xB6C */ char unk_B6C[0x6];
    /* 0xB72 */ s16 unk_B72;
    /* 0xB74 */ s16 unk_B74;
    /* 0xB76 */ char unk_B76[0x16];
    /* 0xB8C */ s16 unk_B8C;
    /* 0xB8E */ char unk_B8E[0x1E];
    /* 0xBAC */ s16 unk_BAC;
    /* 0xBAE */ char unk_BAE[0x46];
    /* 0xBF4 */ f32 unk_BF4;
    /* 0xBF8 */ f32 unk_BF8;
} Unk30BDB8;

extern "C" void FUN_0030bdb8(Unk30BDB8* self); // 0x30BDB8

#endif
