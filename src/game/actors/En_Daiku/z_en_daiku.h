// A carpenter. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Daiku/z_en_daiku.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DAIKU_H
#define MM3D_Z_EN_DAIKU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDaiku;

typedef void (*EnDaikuActionFunc)(struct EnDaiku*, PlayState*);

typedef struct EnDaiku {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_0280[0x828];
    /* 0xAA8 */ EnDaikuActionFunc actionFunc;
    /* 0xAAC */ Path* path;
    /* 0xAB0 */ s16 unk_25C;
    /* 0xAB2 */ s16 unk_25E;
    /* 0xAB4 */ s16 unk_260;
    /* 0xAB6 */ char unk_AB6[0x2];
    /* 0xAB8 */ s16 unk_264;
    /* 0xABA */ s16 unk_266;
    /* 0xABC */ char unk_ABC[0x4];
    /* 0xAC0 */ Vec3f unk_26C;
    /* 0xACC */ s32 unk_278;
    /* 0xAD0 */ s16 unk_27C;
    /* 0xAD2 */ s16 unk_27E;
    /* 0xAD4 */ s16 unk_280;
    /* 0xAD6 */ s16 unk_282;
    /* 0xAD8 */ f32 animEndFrame;
    /* 0xADC */ s16 pathIndex;
    /* 0xADE */ s16 unk_28A;
    /* 0xAE0 */ s16 unk_28C;
} EnDaiku;

#define ENDAIKU_PARAM_FF_0 0
#define ENDAIKU_PARAM_FF_1 1
#define ENDAIKU_PARAM_FF_2 2
#define ENDAIKU_PARAM_FF_3 3

#define ENDAIKU_ANIM_0 0
#define ENDAIKU_ANIM_6 6
#define ENDAIKU_ANIM_7 7
#define ENDAIKU_ANIM_8 8

#define PATH_INDEX_NONE -1

extern u16 sEnDaikuTextIds[]; // 0x00672D0C, mm's sTextIds

void EnDaiku_ChangeAnim(EnDaiku* self, s32 animIndex); // 0x2F6578
void func_80943BDC(EnDaiku* self, PlayState* play);    // 0x56810C
void func_809438F8(EnDaiku* self, PlayState* play);    // 0x56C8AC
void func_80943820(EnDaiku* self);                     // 0x30B824

#ifdef __cplusplus
}
#endif

#endif
