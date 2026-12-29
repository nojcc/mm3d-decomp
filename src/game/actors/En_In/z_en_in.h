// Gorman, the race manager at Gorman Track. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_In/z_en_in.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_IN_H
#define MM3D_Z_EN_IN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIn;

typedef void (*EnInActionFunc)(struct EnIn*, PlayState*);

#define ENIN_PATH_INDEX_NONE 0x3F
#define ENIN_GET_PATH_INDEX(thisx) ((((u32)(thisx)->params) >> 9) & ENIN_PATH_INDEX_NONE)
#define ENIN_ANIM_9 9

typedef struct EnIn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnInActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x2CC];
    /* 0x558 */ Path* path;
    /* 0x55C */ s16 unk244; // mm's name, after its offset there
    /* 0x55E */ char unk_55E[0x9F2];
    /* 0xF50 */ s16 unk_F50;
    /* 0xF52 */ char unk_F52[0x2];
    /* 0xF54 */ s32 unkF54; // mm's unk48C
    /* 0xF58 */ char unk_F58[0x14];
    /* 0xF6C */ struct EnIn* unk4A4; // mm's unk4A4
    /* 0xF70 */ s32 unkF70;          // mm's unk4A8
    /* 0xF74 */ s32 unkF74;          // mm's unk4AC
    /* 0xF78 */ s32 unkF78;          // mm's unk4B0
} EnIn;

#define WEEKEVENTREG_15_08 PACK_WEEKEVENTREG_FLAG(15, 0x08)
#define WEEKEVENTREG_15_10 PACK_WEEKEVENTREG_FLAG(15, 0x10)
#define WEEKEVENTREG_16_01 PACK_WEEKEVENTREG_FLAG(16, 0x01)
#define WEEKEVENTREG_16_02 PACK_WEEKEVENTREG_FLAG(16, 0x02)
#define WEEKEVENTREG_16_04 PACK_WEEKEVENTREG_FLAG(16, 0x04)
#define WEEKEVENTREG_56_04 PACK_WEEKEVENTREG_FLAG(56, 0x04)
#define WEEKEVENTREG_56_08 PACK_WEEKEVENTREG_FLAG(56, 0x08)
#define WEEKEVENTREG_57_01 PACK_WEEKEVENTREG_FLAG(57, 0x01)
#define WEEKEVENTREG_63_40 PACK_WEEKEVENTREG_FLAG(63, 0x40)
#define WEEKEVENTREG_132_02 PACK_WEEKEVENTREG_FLAG(132, 0x02) // MM3D's: the circus-leader mask also checks this
#define WEEKEVENTREG_132_08 PACK_WEEKEVENTREG_FLAG(132, 0x08) // MM3D's: the circus-leader mask's lines on day 2
#define WEEKEVENTREG_132_80 PACK_WEEKEVENTREG_FLAG(132, 0x80) // MM3D's
#define WEEKEVENTREG_133_01 PACK_WEEKEVENTREG_FLAG(133, 0x01) // MM3D's

u16 func_808F3DD4(PlayState* play, EnIn* self, u32 arg2);                         // 0x24A7CC
void EnIn_ChangeAnim(SkelAnime* skelAnime, s32 animIndex);                        // 0x53067C
void EnIn_DoNothing(EnIn* self, PlayState* play);                                 // 0x5219E0
void func_808F3690(EnIn* self, PlayState* play);                                  // 0x5219E4
void FUN_00521a94(EnIn* self, PlayState* play);                                   // 0x521A94, mm's func_808F3618
s32 func_808F5728(PlayState* play, struct EnIn* self, s32 textIndex, s32* state); // 0x3B9780
void func_808F5A94(EnIn* self, PlayState* play);                                  // 0x26F210
void func_808F5A34(EnIn* self, PlayState* play);                                  // 0x521D4C
void FUN_003b96d0(EnIn* self, PlayState* play);                                   // 0x3B96D0, mm's func_808F3CD4
void FUN_003b9728(EnIn* self, PlayState* play);                                   // 0x3B9728, mm's func_808F3AD4
void FUN_00376eec(EnIn* self, PlayState* play);                                   // 0x376EEC, mm's func_808F3C40
void func_808F3D40(EnIn* self, PlayState* play);                                  // 0x376F78
void FUN_00377004(EnIn* self, PlayState* play);                                   // 0x377004, mm's func_808F3B40
void func_808F5B58(EnIn* self, PlayState* play);                                  // 0x2F47B0
void func_808F5C98(EnIn* self, PlayState* play);                                  // 0x4ACBE0
s32 func_808F4270(PlayState* play, EnIn* self, s32 arg2, MessageContext* msgCtx, s32 arg4); // 0x46A92C

#ifdef __cplusplus
}
#endif

#endif
