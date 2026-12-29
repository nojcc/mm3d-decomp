// The actor whose actions are at 0x43F834, 0x43FB78, 0x48EB2C and 0x4C3CEC: an owl statue's, by Sram_ActivateOwl in the
// second. Which actor it is isn't known, so the name is a placeholder.
#ifndef MM3D_UNK_43FB78_H
#define MM3D_UNK_43FB78_H

#include "global.h"

struct Unk43FB78;

typedef s32 (*Unk43FB78ActionFunc)(struct Unk43FB78* self, PlayState* play);

typedef struct Unk43FB78 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x70];
    /* 0x268 */ Unk43FB78ActionFunc actionFunc;
    /* 0x26C */ char unk_26C[0xC];
    /* 0x278 */ s16 csId;
} Unk43FB78;

#ifdef __cplusplus
extern "C" {
#endif

s32 FUN_0043f834(Unk43FB78* self, PlayState* play); // 0x43F834
s32 FUN_0043fb78(Unk43FB78* self, PlayState* play); // 0x43FB78
s32 FUN_0048eb2c(Unk43FB78* self, PlayState* play); // 0x48EB2C
s32 FUN_004c3cec(Unk43FB78* self, PlayState* play); // 0x4C3CEC

#ifdef __cplusplus
}
#endif

#endif
