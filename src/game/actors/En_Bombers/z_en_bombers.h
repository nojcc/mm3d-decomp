// The Bombers. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bombers/z_en_bombers.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BOMBERS_H
#define MM3D_Z_EN_BOMBERS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBombers;

typedef void (*EnBombersActionFunc)(struct EnBombers*, PlayState*);

typedef struct EnBombers {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8E4];
    /* 0xB68 */ EnBombersActionFunc actionFunc;
    /* 0xB6C */ s16 headRotZ;
    /* 0xB6E */ s16 headRotX;
    /* 0xB70 */ char unk_B70[0x2];
    /* 0xB72 */ s16 headRotTargetZ;
    /* 0xB74 */ s16 headRotTargetX;
    /* 0xB76 */ char unk_B76[0x16];
    /* 0xB8C */ s16 npcState;
    /* 0xB8E */ char unk_B8E[0xE];
    /* 0xB9C */ f32 animEndFrame;
    /* 0xBA0 */ char unk_BA0[0xC];
    /* 0xBAC */ s16 action;
    /* 0xBAE */ char unk_BAE[0x2];
    /* 0xBB0 */ s32 animIndex;
    /* 0xBB4 */ ColliderCylinder collider;
} EnBombers; // size = 0xC0C, the profile's

#define ENBOMBERS_ANIM_SIT 6

void EnBombers_ChangeAnim(EnBombers* self, s32 animIndex, f32 playSpeed); // 0x2F6F4C
void FUN_0030bdb8(EnBombers* self);                                       // 0x30BDB8: mm's EnBombers_SetupNpcBehavior
void EnBombers_SetupSitting(EnBombers* self);                             // 0x443890
void EnBombers_TalkWhileSitting(EnBombers* self, PlayState* play);        // 0x46C7EC
void EnBombers_Sitting(EnBombers* self, PlayState* play);                 // 0x335AE4
void FUN_004eebf4(EnBombers* self, PlayState* play);                      // 0x4EEBF4, MM3D's action

#ifdef __cplusplus
}
#endif

#endif
