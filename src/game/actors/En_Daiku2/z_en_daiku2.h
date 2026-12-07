// A carpenter at the Clock Town construction site. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DAIKU2_H
#define MM3D_Z_EN_DAIKU2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/En_Bom/z_en_bom.h"

struct EnDaiku2;

typedef void (*EnDaiku2ActionFunc)(struct EnDaiku2*, PlayState*);

typedef struct EnDaiku2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_0280[0x8F0];
    /* 0xB70 */ EnDaiku2ActionFunc actionFunc;
    /* 0xB74 */ Path* path;
    /* 0xB78 */ s16 unk_25C;   // mm's offset
    /* 0xB7C */ f32 unk_260;   // mm's offset
    /* 0xB80 */ f32 unk_264;   // mm's offset
    /* 0xB84 */ Vec3f unk_268; // mm's offset
    /* 0xB90 */ s16 unk_274;   // mm's offset
    /* 0xB92 */ s16 animIndex;
    /* 0xB94 */ s16 switchFlag;
    /* 0xB96 */ s16 pathIndex;
    /* 0xB98 */ char unk_B98[0x4];
    /* 0xB9C */ s32 unk_280; // mm's offset
    /* 0xBA0 */ f32 animEndFrame;
    /* 0xBA4 */ s16 unk_288; // mm's offset
    /* 0xBA6 */ s16 unk_28A; // mm's offset
} EnDaiku2;

extern u16 sEnDaiku2TextIds[]; // 0x00672DAC, mm's sTextIds

#define ENDAIKU2_ANIM_3 3
#define ENDAIKU2_ANIM_9 9
#define ENDAIKU2_ANIM_10 10

#define PATH_INDEX_NONE -1

void EnDaiku2_ChangeAnim(EnDaiku2* self, s32 animIndex); // 0x2F6D44
s32 func_80BE64C0(EnDaiku2* self, PlayState* play);      // 0x46C708
void func_80BE6BC0(EnDaiku2* self, PlayState* play);     // 0x566360
void func_80BE6CFC(EnDaiku2* self);                      // 0x3BBD18
void func_80BE71D8(EnDaiku2* self, PlayState* play);     // 0x25170C
void func_80BE65B4(EnDaiku2* self, PlayState* play);     // 0x30BB20
void func_80BE6D40(EnDaiku2* self, PlayState* play);     // 0x2A4BFC
void func_80BE6EF0(EnDaiku2* self, PlayState* play);     // 0x281900

#ifdef __cplusplus
}
#endif

#endif
