// Jim, the Bombers' leader. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.h; its fields at MM3D's offsets, 0x8DC past mm's from unk_288 on.
#ifndef MM3D_Z_EN_BOMJIMA_H
#define MM3D_Z_EN_BOMJIMA_H

#include "global.h"
#include "game/actors/En_Bombal/z_en_bombal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BOMBER_ANIM_IDLE 18 // mm's gBomberIdleAnim, an index in MM3D

#define ENBOMJIMA_GET_F(thisx) ((thisx)->params & 0xF)
#define ENBOMJIMA_GET_F0(thisx) (((thisx)->params >> 4) & 0xF)

#define WEEKEVENTREG_11_01 PACK_WEEKEVENTREG_FLAG(11, 0x01)
#define WEEKEVENTREG_11_02 PACK_WEEKEVENTREG_FLAG(11, 0x02)
#define WEEKEVENTREG_11_04 PACK_WEEKEVENTREG_FLAG(11, 0x04)
#define WEEKEVENTREG_11_08 PACK_WEEKEVENTREG_FLAG(11, 0x08)
#define WEEKEVENTREG_11_10 PACK_WEEKEVENTREG_FLAG(11, 0x10)
#define WEEKEVENTREG_77_02 PACK_WEEKEVENTREG_FLAG(77, 0x02)
#define WEEKEVENTREG_85_01 PACK_WEEKEVENTREG_FLAG(85, 0x01)

struct EnBomjima;

typedef void (*EnBomjimaActionFunc)(struct EnBomjima*, PlayState*);

typedef enum EnBomjimaAnimation {
    /* -1 */ ENBOMJIMA_ANIM_NONE = -1,
    /*  0 */ ENBOMJIMA_ANIM_IDLE = 0,
    /*  1 */ ENBOMJIMA_ANIM_HANDS_ON_HIPS = 1,
    /*  3 */ ENBOMJIMA_ANIM_TALK_HANDS_ON_HIPS = 3,
    /*  5 */ ENBOMJIMA_ANIM_WALK = 5,
    /*  6 */ ENBOMJIMA_ANIM_SURPRISE = 6,
    /*  8 */ ENBOMJIMA_ANIM_DAZED = 8,
    /* 15 */ ENBOMJIMA_ANIM_JUMP = 15,
    /* 18 */ ENBOMJIMA_ANIM_RUN = 18,
    /* 20 */ ENBOMJIMA_ANIM_20 = 20 // MM3D's, past mm's list
} EnBomjimaAnimation;

typedef struct EnBomjima {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[OBJECT_CS_LIMB_MAX];
    /* 0x5F8 */ SkelJoint morphTable[OBJECT_CS_LIMB_MAX];
    /* 0x96C */ ZARInfo* zarInfo; // MM3D's: the object's archive (Actor_GetObjectZARInfo), for the skeleton
    /* 0x970 */ EnBomjimaActionFunc actionFunc;
    /* 0x974 */ FaceAnimations faceAnims; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0xB64 */ s16 unk_288;              // mm's names, after their offsets there
    /* 0xB66 */ s16 unk_28A;
    /* 0xB68 */ char unk_B68[0x2];
    /* 0xB6A */ s16 unk_28E;
    /* 0xB6C */ s16 unk_290;
    /* 0xB6E */ char unk_B6E[0x2];
    /* 0xB70 */ s16 unk_294;
    /* 0xB72 */ char unk_B72[0x4];
    /* 0xB76 */ s16 unk_29A;
    /* 0xB78 */ char unk_B78[0x4];
    /* 0xB7C */ s16 action; // EN_BOMJIMA_ACTION_*
    /* 0xB7E */ s16 unk_2A2;
    /* 0xB80 */ Vec3f unk_2A4;
    /* 0xB8C */ Vec3f unk_B8C;
    /* 0xB98 */ s16 unk_2BC;
    /* 0xB9A */ s16 unk_2BE;
    /* 0xB9C */ s16 unk_2C0;
    /* 0xB9E */ s16 unk_2C2;
    /* 0xBA0 */ s16 cutsceneTimer;
    /* 0xBA2 */ s16 unk_2C6;
    /* 0xBA4 */ s16 unk_2C8; // mm's name, after its offset there
    /* 0xBA6 */ s16 unk_2CA; // mm's name, after its offset there
    /* 0xBA8 */ f32 animEndFrame;
    /* 0xBAC */ char unk_BAC[0x4];
    /* 0xBB0 */ s16 csIdList[4];
    /* 0xBB8 */ s16 unk_2DC;
    /* 0xBBA */ s16 cutsceneEnded;
    /* 0xBBC */ s16 unk_2E0; // the blink's frame
    /* 0xBBE */ s16 unk_2E2; // frames to the next blink
    /* 0xBC0 */ s16 unk_2E4; // the bandana: 0 is the red one
    /* 0xBC2 */ s16 unk_2E6;
    /* 0xBC4 */ s16 unk_2E8; // mm's names, after their offsets there
    /* 0xBC6 */ s16 unk_2EA;
    /* 0xBC8 */ s32 animIndex; // ENBOMJIMA_ANIM_*
    /* 0xBCC */ struct EnBombal* bombal;
    /* 0xBD0 */ s16 unk_BD0; // mm's bombalCsId
    /* 0xBD2 */ u8 unk_BD2;  // MM3D's: set, the update gives the actor a gravity of -3 when off the ground
    /* 0xBD3 */ u8 unk_BD3;  // MM3D's: set once the update has checked the ground
    /* 0xBD4 */ ColliderCylinder collider;
} EnBomjima;

extern ColliderCylinderInit sEnBomjimaCylinderInit; // 0x00671984, mm's sCylinderInit
extern u16 D_80C00A4C[];                            // 0x0067196C
extern u16 D_80C00A44[];                            // 0x00671972
extern u16 D_80C00A8C[];                            // 0x0067197A
extern u16 D_80C00A54[];                            // 0x006719BC
extern u16 D_80C00A70[];                            // 0x006719D6

s32 EnBomjima_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3F7438
void EnBomjima_ChangeAnim(EnBomjima* self, s32 animIndex, f32 playSpeed);           // 0x2F6FD8
void func_80BFEA94(EnBomjima* self, PlayState* play);                               // 0x37B208
void func_80BFFD48(EnBomjima* self, PlayState* play);                               // 0x4D2444
void func_80BFF03C(EnBomjima* self, PlayState* play);                               // 0x3E5590
void func_80BFF174(EnBomjima* self, PlayState* play);                               // 0x4D1D6C
void func_80BFF9B0(EnBomjima* self, PlayState* play);                               // 0x4D2340
void func_80BFFB40(EnBomjima* self, PlayState* play);                               // 0x4FF230
void func_80BFFBC4(EnBomjima* self, PlayState* play);                               // 0x4DFE98
void func_80BFFE48(EnBomjima* self, PlayState* play);                               // 0x4FF2AC
void func_80BFFF54(EnBomjima* self, PlayState* play);                               // 0x503720
void EnBomjima_Update(Actor* thisx, PlayState* play);                               // 0x453844
void func_80BFEB1C(EnBomjima* self);                                                // 0x4ADCF0
void func_80BFEB64(EnBomjima* self, PlayState* play);                               // 0x3E5698
void func_80C00234(EnBomjima* self);                                                // 0x30A17C
void func_80BFF52C(EnBomjima* self, PlayState* play);                               // 0x4C4084
void func_80BFF6CC(EnBomjima* self, PlayState* play);                               // 0x4ADC74
void func_80C00284(EnBomjima* self, PlayState* play);                               // 0x568880

static inline void func_80BFE65C(EnBomjima* self) {
    self->unk_2BC = 0;
    self->unk_2C0 = 0;
    self->unk_2BE = 0;
    self->unk_2A2 = 0;
    self->unk_290 = 0;
    self->unk_29A = 0;
}

#ifdef __cplusplus
}
#endif

#endif
