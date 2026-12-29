// A dog. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dg/z_en_dg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DG_H
#define MM3D_Z_EN_DG_H

#include "global.h"
#include "z3Dsubs.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDg;

typedef void (*EnDgActionFunc)(struct EnDg*, PlayState*);

typedef struct EnDg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnDgActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x28C */ char unk_28C[0x4E0];
    /* 0x76C */ ColliderCylinder collider;
    /* 0x7C4 */ Path* path;
    /* 0x7C8 */ s32 currentPoint;
    /* 0x7CC */ u16 dogFlags;
    /* 0x7CE */ s16 timer;
    /* 0x7D0 */ char unk_7D0[0x2];
    /* 0x7D2 */ s16 index;
    /* 0x7D4 */ char unk_7D4[0x2];
    /* 0x7D6 */ s16 sitAfterThrowTimer;
    /* 0x7D8 */ char unk_7D8[0x2];
    /* 0x7DA */ s16 attackTimer;
    /* 0x7DC */ s16 grabState;
    /* 0x7DE */ s16 bremenBarkTimer;
    /* 0x7E0 */ s16 unk_7E0; // MM3D's: counts down before the dog can start falling
    /* 0x7E2 */ char unk_7E2[0x2];
    /* 0x7E4 */ u8 unk_7E4; // MM3D's: set to 1 when the dog is picked up
} EnDg;

#define DOG_FLAG_HELD (1 << 0)
#define DOG_FLAG_BOUNCED (1 << 3)
#define DOG_FLAG_THROWN (1 << 4)
#define DOG_FLAG_FOLLOWING_BREMEN_MASK (1 << 5)

// The dog's animations, indices into sEnDgAnimationInfo; MM3D's table has one more entry before the jump attack
// than mm's (14 there).
typedef enum EnDgAnimation {
    /* 12 */ DOG_ANIM_WALK_BACKWARDS = 12,
    /* 15 */ DOG_ANIM_JUMP_ATTACK = 15
} EnDgAnimation;

extern struct AnimationInfoS sEnDgAnimationInfo[]; // 0x006733E8, mm's sAnimationInfo

extern RacetrackDogInfo sRacetrackDogInfo[]; // 0x00673350

#define ENDG_INDEX_RACETRACK_0 0
#define ENDG_INDEX_RACETRACK_13 13
#define ENDG_INDEX_ROMANI_RANCH 20
#define ENDG_INDEX_SWAMP_SPIDER_HOUSE 21

#define DOG_ANIM_WALK 1
#define DOG_ANIM_RUN 2
#define DOG_ANIM_BARK 3
#define DOG_ANIM_SIT_DOWN 4
#define DOG_ANIM_LYING_DOWN_START 6

#define DOG_GRAB_STATE_NONE 0
#define DOG_GRAB_STATE_HELD 1

void EnDg_ChangeAnim(SkelAnime* skelAnime, struct AnimationInfoS* animationInfo, s32 animIndex); // 0x530494
void EnDg_IdleMove(EnDg* self, PlayState* play);                                                 // 0x242B6C
void EnDg_Talk(EnDg* self, PlayState* play);                                                     // 0x2DC340
void EnDg_SetupTalk(EnDg* self, PlayState* play);                                                // 0x2DC368
void EnDg_SetupIdleMove(EnDg* self, PlayState* play);                                            // 0x2F306C
void EnDg_PlaySfxWalk(EnDg* self);                                                               // 0x2F3114
void EnDg_IdleBark(EnDg* self, PlayState* play);                                                 // 0x242314
void EnDg_Fall(EnDg* self, PlayState* play);                                                     // 0x24241C
void EnDg_JumpAttack(EnDg* self, PlayState* play);                                               // 0x242494
void EnDg_BackAwayFromGoron(EnDg* self, PlayState* play);                                        // 0x31DFFC
void EnDg_ApproachPlayerToAttack(EnDg* self, PlayState* play);                                   // 0x265F20
void EnDg_RunAwayFromGoron(EnDg* self, PlayState* play);                                         // 0x296CEC
void EnDg_ApproachPlayer(EnDg* self, PlayState* play);                                           // 0x31DE5C
void EnDg_SitNextToPlayer(EnDg* self, PlayState* play);                                          // 0x54623C
void EnDg_CheckForBremenMaskMarch(EnDg* self, PlayState* play);                                  // 0x37490C
void EnDg_Held(EnDg* self, PlayState* play);                                                     // 0x296E94
void EnDg_TryPickUp(EnDg* self, PlayState* play);                                                // 0x2F2ED0
void EnDg_Thrown(EnDg* self, PlayState* play);                                                   // 0x2660B0
void FUN_003f88d0(EnDg* self, PlayState* play); // 0x3F88D0: where mm has EnDg_SetupBremenMaskApproachPlayer

static inline void EnDg_PlaySfxGrowl(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_GROAN);
    }
}

static inline void EnDg_PlaySfxBark(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_BARK);
    }
}

#ifdef __cplusplus
}
#endif

#endif
