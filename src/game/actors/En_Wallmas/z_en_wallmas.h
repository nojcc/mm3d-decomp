// Wallmaster. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Wallmas/z_en_wallmas.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WALLMAS_H
#define MM3D_Z_EN_WALLMAS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WALLMASTER_GET_TYPE(thisx) ((thisx)->params)
#define WALLMASTER_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0xFF)
#define WALLMASTER_IS_FROZEN(thisx) ((thisx)->params & 0x80)

typedef enum {
    /* 0 */ WALLMASTER_TYPE_TIMER_ONLY,
    /* 1 */ WALLMASTER_TYPE_PROXIMITY,
    /* 2 */ WALLMASTER_TYPE_FLAG
} WallmasterType;

struct EnWallmas;

typedef void (*EnWallmasActionFunc)(struct EnWallmas*, PlayState*);

#define WALLMASTER_LIMB_MAX 14 // MM3D's skeleton (mm's 25)
#define WALLMASTER_BODYPART_MAX 11

// mm's animations, as MM3D's indices.
#define WALLMASTER_ANIM_DAMAGE ((struct AnimationHeader*)0)
#define WALLMASTER_ANIM_RECOVER_FROM_DAMAGE ((struct AnimationHeader*)1)
#define WALLMASTER_ANIM_JUMP ((struct AnimationHeader*)2)
#define WALLMASTER_ANIM_LUNGE ((struct AnimationHeader*)4)
#define WALLMASTER_ANIM_WALK ((struct AnimationHeader*)7)
#define WALLMASTER_ANIM_STOP_WALK ((struct AnimationHeader*)8)
#define WALLMASTER_ANIM_HOVER ((struct AnimationHeader*)9)
#define WALLMASTER_ANIM_STAND_UP ((struct AnimationHeader*)11)
#define WALLMASTER_ANIM_JUMP_UP ((struct AnimationHeader*)12) // MM3D's: EnWallmas_SetupReturnToCeiling's (mm's jump)

typedef struct EnWallmas {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ void* model; // MM3D's: func_003B9C2C's
    /* 0x288 */ EnWallmasActionFunc actionFunc;
    /* 0x28C */ u8 drawDmgEffType;
    /* 0x28D */ u8 unk_28D; // MM3D's: EnWallmas_Drop clears it as it takes the player
    /* 0x28E */ char unk_28E[0x2];
    /* 0x290 */ s16 timer;
    /* 0x292 */ s16 switchFlag;
    /* 0x294 */ SkelJoint jointTable[WALLMASTER_LIMB_MAX];
    /* 0x56C */ SkelJoint morphTable[WALLMASTER_LIMB_MAX];
    /* 0x844 */ f32 yTarget;
    /* 0x848 */ f32 detectionRadius;
    /* 0x84C */ f32 drawDmgEffAlpha;
    /* 0x850 */ f32 drawDmgEffScale;
    /* 0x854 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x858 */ Vec3f bodyPartsPos[WALLMASTER_BODYPART_MAX];
    /* 0x8DC */ ColliderCylinder collider;
} EnWallmas;

void EnWallmas_Init(Actor* thisx, PlayState* play);                        // 0x405818
void EnWallmas_Destroy(Actor* thisx, PlayState* play);                     // 0x405B04
void EnWallmas_Draw(Actor* thisx, PlayState* play);                        // 0x4637B4
s32 FUN_003898b0(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3898B0, mm's EnWallmas_OverrideLimbDraw
void EnWallmas_TimerInit(EnWallmas* self, PlayState* play);                // 0x30BE94
void EnWallmas_TakePlayer(EnWallmas* self, PlayState* play);               // 0x24DC60

extern f32 D_00686DFC[]; // mm's sYOffsetPerForm

void EnWallmas_WaitForProximity(EnWallmas* self, PlayState* play);  // 0x251188
void EnWallmas_Damage(EnWallmas* self, PlayState* play);            // 0x279724
void EnWallmas_Walk(EnWallmas* self, PlayState* play);              // 0x27B644
void EnWallmas_WaitForSwitchFlag(EnWallmas* self, PlayState* play); // 0x2A8CD8
void EnWallmas_Drop(EnWallmas* self, PlayState* play);              // 0x5567D4
void EnWallmas_ReturnToCeiling(EnWallmas* self, PlayState* play);   // 0x55A89C
void EnWallmas_Land(EnWallmas* self, PlayState* play);              // 0x55E028
void EnWallmas_WaitToDrop(EnWallmas* self, PlayState* play);        // 0x56EDE0

static inline void EnWallmas_SetupReturnToCeiling(EnWallmas* self) {
    self->actor.speed = 0.0f;
    self->timer = 0;
    FUN_0046bf8c(&self->skelAnime, WALLMASTER_ANIM_JUMP_UP, 1.0f, 0.0f,
                 FUN_00240c0c(&self->skelAnime, WALLMASTER_ANIM_JUMP_UP), ANIMMODE_ONCE, -3.0f);
    self->actionFunc = EnWallmas_ReturnToCeiling;
}

static inline void EnWallmas_ProximityOrSwitchInit(EnWallmas* self) {
    self->timer = 0;
    self->actor.draw = NULL;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (WALLMASTER_GET_TYPE(&self->actor) == WALLMASTER_TYPE_PROXIMITY) {
        self->actionFunc = EnWallmas_WaitForProximity;
    } else {
        self->actionFunc = EnWallmas_WaitForSwitchFlag;
    }
}

#ifdef __cplusplus
}
#endif

#endif
