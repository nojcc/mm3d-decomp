// The Carnivorous Lily Pad. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Raf/z_en_raf.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RAF_H
#define MM3D_Z_EN_RAF_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRaf;

typedef void (*EnRafActionFunc)(struct EnRaf*, PlayState*);

typedef struct EnRaf {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x14];
    /* 0x20C */ Unk63A514 skelAnime;
    /* 0x26C */ char unk_26C[0x544];
    /* 0x7B0 */ EnRafActionFunc actionFunc;
    /* 0x7B4 */ char unk_7B4[0x84];
    /* 0x838 */ Vec3f unk_838[1]; // limb scales, by limb; how many is not known
    /* 0x844 */ char unk_844[0xBA];
    /* 0x8FE */ s16 grabTarget;
    /* 0x900 */ char unk_900[0x4];
    /* 0x904 */ f32 animEndFrame;
    /* 0x908 */ char unk_908[0x10];
    /* 0x918 */ u16 timer;
    /* 0x91A */ char unk_91A[0x4];
    /* 0x91E */ s16 unk_91E; // FUN_00521eb8's wait
    /* 0x920 */ char unk_920[0x6];
    /* 0x926 */ s16 unk_926;
    /* 0x928 */ char unk_928[0x2];
    /* 0x92A */ s16 action;
    /* 0x92C */ char unk_92C[0x8];
    /* 0x934 */ ColliderCylinder collider;
} EnRaf;

void EnRaf_ChangeAnim(EnRaf* self, s32 animIndex); // 0x2F6394
void FUN_00521eb8(EnRaf* self, PlayState* play);   // 0x521EB8
void FUN_0056bbd4(EnRaf* self, PlayState* play);   // 0x56BBD4

extern s32 D_0062501C[]; // 0x0062501C: the limbs FUN_00521eb8 sets back

#ifdef __cplusplus
}
#endif

#endif
