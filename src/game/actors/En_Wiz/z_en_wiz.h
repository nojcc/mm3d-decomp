// The Wizrobe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wiz/z_en_wiz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WIZ_H
#define MM3D_Z_EN_WIZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWiz;

typedef void (*EnWizActionFunc)(struct EnWiz*, PlayState*);

typedef struct EnWiz {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x1B30 - 0x1F8];
    /* 0x1B30 */ EnWizActionFunc actionFunc;
    /* 0x1B34 */ s16 action;
    /* 0x1B36 */ char unk_1B36[0x2];
    /* 0x1B38 */ s16 introCutsceneTimer;
    /* 0x1B3A */ s16 fightState;
    /* 0x1B3C */ char unk_1B3C[0x8];
    /* 0x1B44 */ s16 angularVelocity;
    /* 0x1B46 */ s16 alpha;
    /* 0x1B48 */ s16 platformLightAlpha;
    /* 0x1B4A */ s16 targetPlatformLightAlpha;
    /* 0x1B4C */ char unk_1B4C[0x3];
    /* 0x1B4F */ u8 introCutsceneState;
    /* 0x1B50 */ char unk_1B50[0x8];
    /* 0x1B58 */ f32 scale;
    /* 0x1B5C */ char unk_1B5C[0x18];
    /* 0x1B74 */ Vec3f staffTargetFlameScale;
    /* 0x1B80 */ char unk_1B80[0x58];
    /* 0x1BD8 */ ColliderJntSph ghostColliders;
    /* 0x1BF8 */ char unk_1BF8[0x1F70 - 0x1BF8];
    /* 0x1F70 */ s32 platformCount;
    /* 0x1F74 */ char unk_1F74[0x20C4 - 0x1F74];
    /* 0x20C4 */ Vec3s ghostRot[10];
} EnWiz;

#define EN_WIZ_FIGHT_STATE_FIRST_PHASE 0
#define EN_WIZ_ACTION_DAMAGED 4
#define EN_WIZ_INTRO_CS_DISAPPEAR 6
#define EN_WIZ_INTRO_CS_END 7

void EnWiz_SetupAppear(EnWiz* self, PlayState* play); // 0x33E12C
void EnWiz_Disappear(EnWiz* self, PlayState* play);   // 0x554448

#ifdef __cplusplus
}
#endif

#endif
