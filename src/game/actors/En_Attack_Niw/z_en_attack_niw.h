// The Cuccos that attack the player. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Attack_Niw/z_en_attack_niw.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ATTACK_NIW_H
#define MM3D_Z_EN_ATTACK_NIW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAttackNiw;

typedef void (*EnAttackNiwActionFunc)(struct EnAttackNiw*, PlayState*);

#define NIW_ANIM_STILL 0
#define NIW_ANIM_HEAD_PECKING 1
#define NIW_ANIM_PECKING_AND_WAVING 2
#define NIW_ANIM_PECKING_AND_FORFLAPPING 3
#define NIW_ANIM_FREEZE 4
#define NIW_ANIM_PECKING_SLOW_FORFLAPPING 5

// MM3D's offsets; mm's fields from actionFunc on sit 0x3E4 further on.
typedef struct EnAttackNiw {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[9];
    /* 0x458 */ SkelJoint morphTable[9];
    /* 0x62C */ EnAttackNiwActionFunc actionFunc;
    /* 0x630 */ s16 unkTimer24C;
    /* 0x632 */ s16 unusedTimer24E;
    /* 0x634 */ s16 unkTimer250;
    /* 0x636 */ s16 hopTimer;
    /* 0x638 */ s16 randomAngleChangeTimer;
    /* 0x63A */ s16 crySfxTimer;
    /* 0x63C */ s16 flutterSfxTimer;
    /* 0x63E */ s16 unkTimer25A;
    /* 0x640 */ f32 targetBodyRotY;
    /* 0x644 */ f32 targetRightWingRotZ;
    /* 0x648 */ f32 targetLeftWingRotZ;
    /* 0x64C */ f32 unusedRotations[2];
    /* 0x654 */ f32 targetRightWingRotY;
    /* 0x658 */ f32 targetRightWingRotX;
    /* 0x65C */ f32 targetLeftWingRotY;
    /* 0x660 */ f32 targetLeftWingRotX;
    /* 0x664 */ f32 targetHeadRotZ;
    /* 0x668 */ char unk_668[0x2];
    /* 0x66A */ s16 clearRotYToggleTimer;
    /* 0x66C */ char unk_66C[0x2];
    /* 0x66E */ s16 unkToggle28A;
    /* 0x670 */ char unk_670[0x4];
    /* 0x674 */ Vec3f randomTargetCenterOffset;
    /* 0x680 */ char unk_680[0x2C];
    /* 0x6AC */ f32 targetRotX;
    /* 0x6B0 */ f32 targetRotY;
    /* 0x6B4 */ char unk_6B4[0x4];
    /* 0x6B8 */ f32 rotStep;
    /* 0x6BC */ f32 targetXZSpeed;
    /* 0x6C0 */ f32 targetHeight;
} EnAttackNiw;

void EnAttackNiw_AnimateWingHead(EnAttackNiw* self, PlayState* play, s16 animIndex); // 0x3C09F4
void EnAttackNiw_FlyAway(EnAttackNiw* self, PlayState* play);                        // 0x27C5E4
void EnAttackNiw_AimAtPlayer(EnAttackNiw* self, PlayState* play);                    // 0x3E8EF4
void EnAttackNiw_EnterViewFromOffscreen(EnAttackNiw* self, PlayState* play);         // 0x3E7DFC
void EnAttackNiw_Init(Actor* thisx, PlayState* play);                                // 0x477C7C

extern InitChainEntry sEnAttackNiwInitChain[]; // 0x00670300

static inline s32 EnAttackNiw_IsOnScreen(EnAttackNiw* self, PlayState* play) {
    s16 screenPosX;
    s16 screenPosY;

    Actor_SetFocus(&self->actor, self->targetHeight);
    Actor_GetScreenPos(play, &self->actor, &screenPosX, &screenPosY);

    if ((self->actor.projectedPos.z < -20.0f) || !((screenPosX >= 0) && (screenPosX <= SCREEN_WIDTH)) ||
        (screenPosY < 0) || (screenPosY > SCREEN_HEIGHT)) {
        return false;
    }
    return true;
}

#ifdef __cplusplus
}
#endif

#endif
