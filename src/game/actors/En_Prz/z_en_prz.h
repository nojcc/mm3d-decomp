// The Skullfish. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Prz/z_en_prz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PRZ_H
#define MM3D_Z_EN_PRZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPrz;

typedef void (*EnPrzActionFunc)(struct EnPrz*, PlayState*);

typedef struct EnPrz {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[4];
    /* 0x354 */ SkelJoint morphTable[4];
    /* 0x424 */ EnPrzActionFunc actionFunc;
    /* 0x428 */ u8 unk_1C8;
    /* 0x42C */ Vec3f unk_1CC;
    /* 0x438 */ Vec3f unk_1D8;
    /* 0x444 */ s16 unk_1E4;
    /* 0x446 */ s16 unk_1E6;
    /* 0x448 */ s16 unk_1E8;
    /* 0x44A */ s16 unk_1EA;
    /* 0x44C */ s16 unk_1EC;
    /* 0x44E */ s16 unk_1EE;
    /* 0x450 */ char unk_450[0x2];
    /* 0x452 */ s16 unk_1F2;
    /* 0x454 */ char unk_454[0x8];
    /* 0x45C */ s16 unk_1FC;
    /* 0x45E */ s16 unk_1FE;
    /* 0x460 */ char unk_460[0x2];
    /* 0x462 */ s16 unk_202;
    /* 0x464 */ s32 animIndex;
    /* 0x468 */ f32 unk_208;
    /* 0x46C */ f32 unk_20C;
    /* 0x470 */ f32 unk_210;
    /* 0x474 */ f32 unk_214;
    /* 0x478 */ f32 unk_218;
    /* 0x47C */ char unk_47C[0x4];
    /* 0x480 */ Actor* unk_220;
    /* 0x484 */ ColliderCylinder collider;
} EnPrz;

#define ENPRZ_GET(thisx) ((thisx)->params & 0xFF)

#define ENPRZ_ANIM_0 0
#define ENPRZ_ANIM_2 2

void EnPrz_ChangeAnim(EnPrz* self, s32 animIndex);        // 0x2F7638
void FUN_00561ec8(EnPrz* self, PlayState* play);          // 0x561EC8
void func_80A76634(EnPrz* self, PlayState* play);         // 0x27CACC
void FUN_00542598(EnPrz* self, s16 yaw, PlayState* play); // 0x542598: where mm calls func_80A76070
void func_80A76B14(EnPrz* self, PlayState* play);         // 0x551884
void EnPrz_Update(Actor* thisx, PlayState* play);         // 0x268A70
void FUN_00327e7c(Actor* thisx, PlayState* play);         // 0x327E7C, mm's EnPrz_Destroy

#ifdef __cplusplus
}
#endif

#endif
