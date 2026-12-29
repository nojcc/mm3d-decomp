// The Bombers' leader, Jim, at the hideout entrance. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOM_BOWL_MAN_H
#define MM3D_Z_EN_BOM_BOWL_MAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
u32 FUN_004b6d24(void); // 0x4B6D24: returns 0, as the draw's limb callback
#endif

struct EnBomBowlMan;

typedef void (*EnBomBowlManActionFunc)(struct EnBomBowlMan*, PlayState*);

typedef struct EnBomBowlMan {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x6E8];
    /* 0x96C */ FaceAnimations faceAnims; // where mm has the texture segments of the eyes, the number and the bandana
    /* 0xB5C */ EnBomBowlManActionFunc actionFunc;
    /* 0xB60 */ char unk_B60[0x8];
    /* 0xB68 */ s16 unk_290; // mm's name, after its offset there
    /* 0xB6A */ char unk_B6A[0x2];
    /* 0xB6C */ Path* path;
    /* 0xB70 */ s16 unk_298; // mm's name, after its offset there
    /* 0xB72 */ s16 pathIndex;
    /* 0xB74 */ s16 unk_29C; // likewise
    /* 0xB76 */ char unk_B76[0x2];
    /* 0xB78 */ Vec3f unk_2A0; // likewise
    /* 0xB84 */ char unk_B84[0xC];
    /* 0xB90 */ s16 unk_2B8; // likewise
    /* 0xB92 */ char unk_B92[0x2];
    /* 0xB94 */ s16 unk_2BC; // likewise
    /* 0xB96 */ char unk_B96[0x2];
    /* 0xB98 */ s16 unk_2C0; // likewise
    /* 0xB9A */ s16 unk_2C2; // likewise
    /* 0xB9C */ f32 animEndFrame;
    /* 0xBA0 */ f32 unk_2C8; // likewise
    /* 0xBA4 */ s16 csIdList[4];
    /* 0xBAC */ s16 unk_2D4; // likewise
    /* 0xBAE */ s16 csId;
    /* 0xBB0 */ struct EnBomBowlMan* unk_2D8;    // likewise
    /* 0xBB4 */ struct EnBomBowlMan* unk_2DC[5]; // likewise
    /* 0xBC8 */ s16 unk_2F0;                     // mm's name, after its offset there
    /* 0xBCA */ char unk_BCA[0x2];
    /* 0xBCC */ s16 unk_2F4; // likewise
    /* 0xBCE */ s16 unk_2F6; // likewise
    /* 0xBD0 */ s32 animIndex;
} EnBomBowlMan;

#define ENBOMBOWLMAN_F0_0 0

#define ENBOMBOWLMAN_ANIM_IDLE 0
#define ENBOMBOWLMAN_ANIM_HANDS_ON_HIPS 1
#define ENBOMBOWLMAN_ANIM_TALK_HANDS_ON_HIPS 3
#define ENBOMBOWLMAN_ANIM_TURN_AROUND 11
#define ENBOMBOWLMAN_ANIM_SHOW_NUMBER 12
#define ENBOMBOWLMAN_ANIM_TALK_SHOWING_NUMBER 13
#define ENBOMBOWLMAN_ANIM_JUMP 15
#define ENBOMBOWLMAN_ANIM_SALUTE 17
#define ENBOMBOWLMAN_ANIM_RUN 18

#define BOMBERS_NOTEBOOK_EVENT_MET_BOMBERS 0
#define BOMBERS_NOTEBOOK_EVENT_LEARNED_SECRET_CODE 46       // MM3D's number
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_BOMBERS_NOTEBOOK 47 // MM3D's number

// 21 entries: MM3D's table has one more animation than mm's 20, so the modes sit at +0x54.
typedef struct EnBomBowlManAnimTable {
    /* 0x00 */ struct AnimationHeader* anims[21];
    /* 0x54 */ u8 modes[21];
} EnBomBowlManAnimTable;

extern EnBomBowlManAnimTable sEnBomBowlManAnims; // 0x00671B18, mm's sAnimations then sAnimationModes

extern u16 D_809C618C[]; // 0x00671AD0
extern u16 D_809C6198[]; // 0x00671AC8

void EnBomBowlMan_ChangeAnim(EnBomBowlMan* self, s32 animIndex, f32 playSpeed); // 0x2F7358
void EnBomBowlMan_Draw(Actor* thisx, PlayState* play);                          // 0x4D82E0
void func_809C5408(EnBomBowlMan* self, PlayState* play);                        // 0x3805D0
void func_809C5738(EnBomBowlMan* self, PlayState* play);                        // 0x33E380
void func_809C4DA4(EnBomBowlMan* self, PlayState* play);                        // 0x49076C
void func_809C5598(EnBomBowlMan* self, PlayState* play);                        // 0x380728
void func_809C59F0(EnBomBowlMan* self, PlayState* play);                        // 0x2C456C
void func_809C59A4(EnBomBowlMan* self, PlayState* play);                        // 0x3E86D8
void func_809C5AA4(EnBomBowlMan* self, PlayState* play);                        // 0x443C58
void func_809C5BF4(EnBomBowlMan* self, PlayState* play);                        // 0x4AED1C
void func_809C5B1C(EnBomBowlMan* self, PlayState* play);                        // 0x4EEB68
void FUN_004d2818(EnBomBowlMan* self, PlayState* play);                         // 0x4D2818, mm's func_809C51B4

#ifdef __cplusplus
}
#endif

#endif
