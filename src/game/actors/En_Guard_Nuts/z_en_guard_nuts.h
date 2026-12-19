// The Deku Palace guards. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Guard_Nuts/z_en_guard_nuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GUARD_NUTS_H
#define MM3D_Z_EN_GUARD_NUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGuardNuts;

typedef void (*EnGuardNutsActionFunc)(struct EnGuardNuts*, PlayState*);

typedef struct EnGuardNuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x59C];
    /* 0x824 */ EnGuardNutsActionFunc actionFunc;
    /* 0x828 */ s16 eyeState;
    /* 0x82A */ s16 blinkTimer;
    /* 0x82C */ s16 timer;
    /* 0x82E */ char unk_82E[0x2];
    /* 0x830 */ s32 animIndex;
    /* 0x834 */ s16 state;
    /* 0x836 */ s16 guardNumber;
    /* 0x838 */ s32 guardTextIndex;
    /* 0x83C */ u8 hasCompletedConversation;
    /* 0x840 */ Vec3f guardPos;
    /* 0x84C */ Vec3s headRot;
    /* 0x852 */ Vec3s targetHeadPos;
    /* 0x858 */ char unk_858[0x4];
    /* 0x85C */ ColliderCylinder collider;
} EnGuardNuts;

typedef enum GuardNutsAnimation {
    /* 0 */ GUARD_NUTS_ANIM_WAIT_HEAD_TILT,
    /* 1 */ GUARD_NUTS_ANIM_WALK,
    /* 2 */ GUARD_NUTS_ANIM_DIG,
    /* 3 */ GUARD_NUTS_ANIM_WALK_2
} GuardNutsAnimation;

#define GUARD_NUTS_WAIT_STATE 0
#define GUARD_NUTS_TALKING_STATE 1
#define WEEKEVENTREG_23_20 PACK_WEEKEVENTREG_FLAG(23, 0x20)
#define GUARD_NUTS_BURROWED_STATE 3
#define GUARD_NUTS_UNK_STATE 4

extern u16 sEnGuardNutsTextIds[]; // 0x00678628, mm's sTextIds

void EnGuardNuts_ChangeAnim(EnGuardNuts* self, s32 animIndex);      // 0x2F718C
void EnGuardNuts_Burrow(EnGuardNuts* self, PlayState* play);        // 0x2FAC94
void EnGuardNuts_SetupWait(EnGuardNuts* self);                      // 0x30C368
void EnGuardNuts_Unburrow(EnGuardNuts* self, PlayState* play);      // 0x414F24
void EnGuardNuts_SetupUnburrow(EnGuardNuts* self, PlayState* play); // 0x555B78
void func_80ABB590(EnGuardNuts* self, PlayState* play);             // 0x3E9B2C
void EnGuardNuts_Update(Actor* thisx, PlayState* play);             // 0x4B7F94
void EnGuardNuts_Wait(EnGuardNuts* self, PlayState* play);          // 0x570B44

#ifdef __cplusplus
}
#endif

#endif
