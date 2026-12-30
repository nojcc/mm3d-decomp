// The Bombers. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bombers/z_en_bombers.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMBERS_H
#define MM3D_Z_EN_BOMBERS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBombers;

#define ENBOMBERS_GET_NUMBER(thisx) ((thisx)->params & 0xF)
#define ENBOMBERS_GET_TYPE(thisx) (((thisx)->params >> 4) & 0xF)
#define ENBOMBERS_TYPE_NPC 0
typedef enum {
    /* 0 */ ENBOMBERS_NO_1,
    /* 1 */ ENBOMBERS_NO_2,
    /* 2 */ ENBOMBERS_NO_3,
    /* 3 */ ENBOMBERS_NO_4,
    /* 4 */ ENBOMBERS_NO_5
} EnBombersNumber;

typedef struct EnBombersUnk970 {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ char unk_1[0xF];
} EnBombersUnk970; // size = 0x10

// The archive's data file 0, as EnBombers_Init reads it.
typedef struct EnBombersData {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 count;
    /* 0x4 */ EnBombersUnk970 entries[1];
} EnBombersData;

typedef void (*EnBombersActionFunc)(struct EnBombers*, PlayState*);

typedef struct EnBombers {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[OBJECT_CS_LIMB_MAX];
    /* 0x5F8 */ SkelJoint morphTable[OBJECT_CS_LIMB_MAX];
    /* 0x96C */ struct ZARInfo* zarInfo;
    /* 0x970 */ EnBombersUnk970* unk_970;
    /* 0x974 */ EnBombersUnk970* unk_974;
    /* 0x978 */ FaceAnimations faceAnims;
    /* 0xB68 */ EnBombersActionFunc actionFunc;
    /* 0xB6C */ s16 headRotZ;
    /* 0xB6E */ s16 headRotX;
    /* 0xB70 */ char unk_B70[0x2];
    /* 0xB72 */ s16 headRotTargetZ;
    /* 0xB74 */ s16 headRotTargetX;
    /* 0xB76 */ char unk_B76[0x6];
    /* 0xB7C */ u16 unk_B7C;
    /* 0xB7E */ char unk_B7E[0xE];
    /* 0xB8C */ s16 npcState;
    /* 0xB8E */ char unk_B8E[0xE];
    /* 0xB9C */ f32 animEndFrame;
    /* 0xBA0 */ char unk_BA0[0x4];
    /* 0xBA4 */ s16 eyeIndex;
    /* 0xBA6 */ char unk_BA6[0x2];
    /* 0xBA8 */ s16 type;
    /* 0xBAA */ s16 number;
    /* 0xBAC */ s16 action;
    /* 0xBAE */ char unk_BAE[0x2];
    /* 0xBB0 */ s32 animIndex;
    /* 0xBB4 */ ColliderCylinder collider;
} EnBombers; // size = 0xC0C, the profile's

#define ENBOMBERS_ANIM_SIT 6
#define ENBOMBERS_SKEL_ANIM_IDLE 18 // gBomberIdleAnim's index in the object

void* FUN_0060a720(struct ZARInfo* zarInfo, u32 index);                                 // 0x60A720
u32 FUN_004f950c(EnBombers* self, PlayState* play, EnBombersUnk970** entries, s32 max); // 0x4F950C

s32 EnBombers_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3F7078
void FUN_004ca890(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);              // 0x4CA890: the PostLimbDraw
void EnBombers_ChangeAnim(EnBombers* self, s32 animIndex, f32 playSpeed);           // 0x2F6F4C
void FUN_0030bdb8(EnBombers* self);                                // 0x30BDB8: mm's EnBombers_SetupNpcBehavior
void EnBombers_SetupSitting(EnBombers* self);                      // 0x443890
void EnBombers_TalkWhileSitting(EnBombers* self, PlayState* play); // 0x46C7EC
void EnBombers_Sitting(EnBombers* self, PlayState* play);          // 0x335AE4
void FUN_004eebf4(EnBombers* self, PlayState* play);               // 0x4EEBF4, MM3D's action

#ifdef __cplusplus
}
#endif

#endif
