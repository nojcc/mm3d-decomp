// Pamela, the girl at the Music Box House. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pamera/z_en_pamera.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PAMERA_H
#define MM3D_Z_EN_PAMERA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PAMELA_LIMB_HEAD 8 // MM3D's number

struct EnPamera;

typedef void (*EnPameraActionFunc)(struct EnPamera*, PlayState*);

typedef struct EnPamera {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x940];
    /* 0xC20 */ s32 animIndex; // MM3D's: the animation EnPamera_ChangeAnim last set
    /* 0xC24 */ EnPameraActionFunc actionFunc;
    /* 0xC28 */ char unk_C28[0x4];
    /* 0xC2C */ Vec3s* pathPoints;
    /* 0xC30 */ s32 waypointIndex;
    /* 0xC34 */ s32 pathCount;
    /* 0xC38 */ s32 additionalPathIndex;
    /* 0xC3C */ char unk_C3C[0x10];
    /* 0xC4C */ s16 unk_310; // mm's names, after their offsets there
    /* 0xC4E */ char unk_C4E[0x2];
    /* 0xC50 */ s16 unk_314;
    /* 0xC52 */ char unk_C52[0x6];
    /* 0xC58 */ s16 hideInisdeTimer; // mm's spelling
    /* 0xC5A */ s16 unk_31E;         // mm's name, after its offset there
    /* 0xC5C */ char unk_C5C[0x2];
    /* 0xC5E */ s16 unk_322;
    /* 0xC60 */ u16 unk_324; // mm's name: the message the dialogue is on
} EnPamera;

#define PAMELA_ANIM_0 0
#define PAMELA_ANIM_1 1
#define PAMELA_ANIM_2 2
#define PAMELA_ANIM_6 6
#define PAMELA_ANIM_10 10
#define PAMELA_ANIM_12 12

#define NA_SE_EV_PAMERA_WALK 0x10003E1

extern AnimationInfo sEnPameraAnimationInfo[]; // 0x0067FF84, mm's sAnimationInfo

void func_80BD8B70(EnPamera* self, PlayState* play);           // 0x3FFFE4
void func_80BD8CCC(EnPamera* self);                            // 0x4EAA5C
void func_80BD8758(EnPamera* self, PlayState* play);           // 0x3FFD04
void func_80BD8A7C(EnPamera* self, PlayState* play);           // 0x3A2F9C
void func_80BD8DB0(EnPamera* self, PlayState* play);           // 0x4B9D88
void func_80BD9938(EnPamera* self);                            // 0x4CBF50
void func_80BD994C(EnPamera* self, PlayState* play);           // 0x42F128
void EnPamera_HandleDialogue(EnPamera* self, PlayState* play); // 0x3A30B0
void func_80BDA1C8(EnPamera* self, PlayState* play);           // 0x4A22A8
void func_80BD8D1C(EnPamera* self, PlayState* play);           // 0x4A23BC
void func_80BD8F60(EnPamera* self, PlayState* play);           // 0x3D3C14
void func_80BDA0FC(EnPamera* self, PlayState* play);           // 0x45C9D4
void func_80BDA2E0(EnPamera* self, PlayState* play);           // 0x480B88

static inline void func_80BD93CC(EnPamera* self, s16 arg1, s16 arg2) {
    self->unk_310 = arg1;
    self->unk_314 = arg2;
}

#ifdef __cplusplus
}
#endif

#endif
