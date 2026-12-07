// The Dragonfly. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GRASSHOPPER_H
#define MM3D_Z_EN_GRASSHOPPER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGrasshopper;

// MM3D's dragonfly has 8 body parts where mm's has 12.
#define DRAGONFLY_BODYPART_MAX 8

typedef void (*EnGrasshopperActionFunc)(struct EnGrasshopper*, PlayState*);

typedef struct EnGrasshopper {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x95C];
    /* 0xBDC */ EnGrasshopperActionFunc actionFunc;
    /* 0xBE0 */ u8 decision;
    /* 0xBE1 */ char unk_BE1[0x3];
    /* 0xBE4 */ s16 timer;
    /* 0xBE6 */ s16 waitTimer;
    /* 0xBE8 */ s16 postBankTimer;
    /* 0xBEA */ s16 drawDmgEffTimer;
    /* 0xBEC */ s16 drawDmgEffType;
    /* 0xBEE */ char unk_BEE[0xA];
    /* 0xBF8 */ Vec3f bodyPartsPos[DRAGONFLY_BODYPART_MAX];
    /* 0xC58 */ char unk_C58[0x2];
    /* 0xC5A */ s16 splashCount;
    /* 0xC5C */ s16 action;
    /* 0xC5E */ char unk_C5E[0x2];
    /* 0xC60 */ s16 bankState;
    /* 0xC62 */ char unk_C62[0xA];
    /* 0xC6C */ f32 animEndFrame;
    /* 0xC70 */ f32 approachSpeed;
    /* 0xC74 */ char unk_C74[0x1C];
    /* 0xC90 */ s16 bobPhase;
    /* 0xC92 */ char unk_C92[0x26];
    /* 0xCB8 */ Vec3f targetApproachPos;
    /* 0xCC4 */ Vec3f tailTipPos;
    /* 0xCD0 */ char unk_CD0[0x120];
    /* 0xDF0 */ f32 waterSurface;
    /* 0xDF4 */ char unk_DF4[0xC];
    /* 0xE00 */ Vec3s targetBankRot;
} EnGrasshopper;

typedef enum EnGrasshopperAction {
    /* 1 */ DRAGONFLY_ACTION_ROAM_IN_CIRCLES = 1,
    /* 4 */ DRAGONFLY_ACTION_DECIDE_ACTION = 4,
    /* 10 */ DRAGONFLY_ACTION_FALL = 10
} EnGrasshopperAction;

typedef enum EnGrasshopperAnimation {
    /* 1 */ DRAGONFLY_ANIM_LOWER_TAIL = 1,
    /* 7 */ DRAGONFLY_ANIM_FALL = 7
} EnGrasshopperAnimation;

typedef enum EnGrasshopperDecision {
    /* 0 */ DRAGONFLY_DECISION_ATTACK
} EnGrasshopperDecision;

typedef enum EnGrasshopperBankState {
    /* 0 */ DRAGONFLY_BANK_STATE_BANKING,
    /* 1 */ DRAGONFLY_BANK_STATE_DONE
} EnGrasshopperBankState;

#define NA_SE_EN_BATTA_FLY 0x1000508       // SFX_FLAG folded in
#define NA_SE_EV_BOMB_DROP_WATER 0x100026D // MM3D's id

void EnGrasshopper_RoamInCircles(EnGrasshopper* self, PlayState* play);  // 0x37E490
void EnGrasshopper_ChangeAnim(EnGrasshopper* self, s32 animIndex);       // 0x2F6704
void EnGrasshopper_Fall(EnGrasshopper* self, PlayState* play);           // 0x2C2368
void EnGrasshopper_DecideAction(EnGrasshopper* self, PlayState* play);   // 0x4ADB1C
void EnGrasshopper_ApproachPlayer(EnGrasshopper* self, PlayState* play); // 0x3E52D4

#ifdef __cplusplus
}
#endif

#endif
