// Gekko, the frog of the Woodfall Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PAMETFROG_H
#define MM3D_Z_EN_PAMETFROG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPametfrog;

#define GEKKO_LIMB_HEAD 10 // MM3D's skeleton (EnPametfrog_PostLimbDraw); mm's is 20
#define GEKKO_LIMB_MAX 21  // MM3D's skeleton (EnPametfrog_Init); mm's has 24

typedef enum GekkoBodyPart {
    /* -1 */ GEKKO_BODYPART_NONE = -1,
    /*  0 */ GEKKO_BODYPART_WAIST,
    /*  1 */ GEKKO_BODYPART_LEFT_SHIN,
    /*  2 */ GEKKO_BODYPART_LEFT_FOOT,
    /*  3 */ GEKKO_BODYPART_RIGHT_SHIN,
    /*  4 */ GEKKO_BODYPART_RIGHT_FOOT,
    /*  5 */ GEKKO_BODYPART_LEFT_UPPER_ARM,
    /*  6 */ GEKKO_BODYPART_LEFT_FOREARM,
    /*  7 */ GEKKO_BODYPART_LEFT_HAND,
    /*  8 */ GEKKO_BODYPART_RIGHT_UPPER_ARM,
    /*  9 */ GEKKO_BODYPART_RIGHT_FOREARM,
    /* 10 */ GEKKO_BODYPART_RIGHT_HAND,
    /* 11 */ GEKKO_BODYPART_JAW,
    /* 12 */ GEKKO_BODYPART_MAX
} GekkoBodyPart;

typedef void (*EnPametfrogActionFunc)(struct EnPametfrog*, PlayState*);

// MM3D's skeleton and the byte after it that MM3D sets with each change of animation, addressed together from the
// skeleton (its stores keep their place among the actor's: a store through the skeleton's pointer).
typedef struct EnPametfrogSkeleton {
    /* 0x00 */ SkelAnime skelAnime;
    /* 0x88 */ char unk_88[0x1];
    /* 0x89 */ u8 unk_89; // the actor's 0x281 (MM3D only)
} EnPametfrogSkeleton;

static inline void EnPametfrogSkeleton_SetUnk89(EnPametfrogSkeleton* skeleton, u8 value) {
    skeleton->unk_89 = value;
}

typedef struct EnPametfrog {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnPametfrogSkeleton skeleton;
    /* 0x284 */ SkelJoint jointTable[GEKKO_LIMB_MAX];
    /* 0x6C8 */ SkelJoint morphTable[GEKKO_LIMB_MAX];
    /* 0xB0C */ EnPametfrogActionFunc actionFunc;
    /* 0xB10 */ u8 drawDmgEffType;
    /* 0xB11 */ u8 wallPauseTimer; // Gekko stops 10 times along wall/ceiling after being blown off of Snapper
    /* 0xB12 */ u8 unk_2AE;        // mm's name, after its offset there
    /* 0xB14 */ s16 csId;
    /* 0xB16 */ s16 params;
    /* 0xB18 */ s16 quakeIndex;
    /* 0xB1A */ s16 timer;
    /* 0xB1C */ s16 spinYaw;
    /* 0xB1E */ s16 subCamId;
    /* 0xB20 */ s16 freezeTimer;
    /* 0xB24 */ f32 wallRotation;
    /* 0xB28 */ f32 drawDmgEffAlpha;
    /* 0xB2C */ f32 drawDmgEffScale;
    /* 0xB30 */ f32 drawDmgEffFrozenSteamScale;
    /* 0xB34 */ Vec3f unk_2D0; // mm's names, after their offsets there
    /* 0xB40 */ Vec3f unk_2DC;
    /* 0xB4C */ Vec3f unk_2E8;
    /* 0xB58 */ Vec3f bodyPartsPos[GEKKO_BODYPART_MAX];
    /* 0xBE8 */ ColliderJntSph collider;
    /* 0xC08 */ ColliderJntSphElement colElement[2];
} EnPametfrog; // size = 0xCA8

// The Snapper, as far as the Gekko reads it.
typedef struct EnBigpamet {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xAE4];
    /* 0xCDC */ f32 unk_2AC; // mm's name, after its offset there
} EnBigpamet;

typedef enum EnPametfrogParam {
    /* 0 */ GEKKO_PRE_SNAPPER,
    /* 1 */ GEKKO_GET_SNAPPER,
    /* 2 */ GEKKO_INIT_SNAPPER,
    /* 3 */ GEKKO_ON_SNAPPER,
    /* 4 */ GEKKO_REAR_ON_SNAPPER,
    /* 5 */ GEKKO_CUTSCENE,
    /* 6 */ GEKKO_FALL_OFF_SNAPPER,
    /* 7 */ GEKKO_RETURN_TO_SNAPPER,
    /* 8 */ GEKKO_JUMP_ON_SNAPPER,
    /* 9 */ GEKKO_DEFEAT
} EnPametfrogParam;

#define ACTOR_EN_MINIFROG 0x20
#define ACTOR_EN_BIGPAMET 0xE0
#define TATL_HINT_ID_GEKKO_SNAPPER 0x45
#define TATL_HINT_ID_GEKKO_GIANT_SLIME 0x5F
#define WEEKEVENTREG_32_40 PACK_WEEKEVENTREG_FLAG(32, 0x40)
#define WEEKEVENTREG_32_80 PACK_WEEKEVENTREG_FLAG(32, 0x80)
#define WEEKEVENTREG_33_01 PACK_WEEKEVENTREG_FLAG(33, 0x01)
#define WEEKEVENTREG_33_02 PACK_WEEKEVENTREG_FLAG(33, 0x02)
#define NA_SE_EN_FROG_PUNCH1 0x10005C9 // MM3D's sound ids
#define NA_SE_EN_FROG_KICK 0x10005CE
#define NA_SE_EN_NPC_APPEAR 0x10006EF
#define NA_SE_EN_FROG_JUMP 0x10005C3
#define NA_SE_EV_WALK_WATER 0x1000358
#define NA_SE_EN_FROG_DAMAGE 0x100053B
#define NA_SE_EN_FROG_DEAD 0x100053E
#define NA_SE_EN_FROG_GREET 0x10005C4
#define NA_SE_EN_FROG_REAL 0x100053A
#define NA_SE_EN_FROG_VOICE2 0x1000609
#define NA_SE_EN_FROG_RUNAWAY2 0x1000614
#define NA_SE_EN_BOMCHU_WALK 0x1000490
#define NA_SE_EN_COMMON_FREEZE_SMALL 0x1000308 // mm's NA_SE_EV_ICE_MELT

// MM3D's animations are indices (FUN_0050f550).
#define GEKKO_ANIM_FULL_FIST_PUMP ((struct AnimationHeader*)3)   // mm's gGekkoFullFistPumpAnim
#define GEKKO_ANIM_STANDING_IDLE ((struct AnimationHeader*)16)   // mm's gGekkoStandingIdleAnim
#define GEKKO_ANIM_JUMP_ON_SNAPPER ((struct AnimationHeader*)17) // mm's gGekkoJumpOnSnapperAnim
#define GEKKO_ANIM_QUICK_FIST_PUMP ((struct AnimationHeader*)18) // mm's gGekkoQuickFistPumpAnim
#define GEKKO_ANIM_SQUEEZE ((struct AnimationHeader*)19)         // mm's gGekkoSqueezeAnim
#define GEKKO_ANIM_LAND_ON_SNAPPER ((struct AnimationHeader*)20) // mm's gGekkoLandOnSnapperAnim
#define GEKKO_ANIM_WIGGLE ((struct AnimationHeader*)21)          // mm's gGekkoWiggleAnim
#define GEKKO_ANIM_WINDUP_PUNCH ((struct AnimationHeader*)0)     // mm's gGekkoWindupPunchAnim
#define GEKKO_ANIM_BOXING_STANCE ((struct AnimationHeader*)2)    // mm's gGekkoBoxingStanceAnim
#define GEKKO_ANIM_CALL ((struct AnimationHeader*)5)             // mm's gGekkoCallAnim
#define GEKKO_ANIM_FALL_IN_AIR ((struct AnimationHeader*)7)      // mm's gGekkoFallInAirAnim
#define GEKKO_ANIM_RECOVER ((struct AnimationHeader*)11)         // mm's gGekkoRecoverAnim
#define GEKKO_ANIM_JAB_PUNCH ((struct AnimationHeader*)12)       // mm's gGekkoJabPunchAnim
#define GEKKO_ANIM_JUMP_FORWARD ((struct AnimationHeader*)13)    // mm's gGekkoJumpForwardAnim
#define GEKKO_ANIM_KICK ((struct AnimationHeader*)14)            // mm's gGekkoKickAnim
#define GEKKO_ANIM_FALL_ON_GROUND ((struct AnimationHeader*)15)  // mm's gGekkoFallOnGroundAnim
#define GEKKO_ANIM_LOOK_AROUND ((struct AnimationHeader*)23)     // mm's gGekkoLookAroundAnim
#define GEKKO_ANIM_HOOK_PUNCH ((struct AnimationHeader*)25)      // mm's gGekkoHookPunchAnim

#define SUB_CAM_ID_DONE 0

void EnPametfrog_Init(Actor* thisx, PlayState* play);                              // 0x45CA38
void FUN_0045ccb8(Actor* thisx, PlayState* play);                                  // 0x45CCB8
void EnPametfrog_Draw(Actor* thisx, PlayState* play);                              // 0x4A242C
void EnPametfrog_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x3ECDA4
void EnPametfrog_DefeatGekko(EnPametfrog* self, PlayState* play);                  // 0x25019C
void EnPametfrog_DefeatSnapper(EnPametfrog* self, PlayState* play);                // 0x250624
void EnPametfrog_SpawnFrog(EnPametfrog* self, PlayState* play);                    // 0x250CEC
void EnPametfrog_SetupLookAround(EnPametfrog* self);                               // 0x46D0F8
void EnPametfrog_LookAround(EnPametfrog* self, PlayState* play);                   // 0x37FD74
void EnPametfrog_MeleeAttack(EnPametfrog* self, PlayState* play);                  // 0x3E9400
void EnPametfrog_JumpToLink(EnPametfrog* self, PlayState* play);                   // 0x37FAC8
void EnPametfrog_JumpOnGround(EnPametfrog* self, PlayState* play);                 // 0x46F3F4
void EnPametfrog_RunToSnapper(EnPametfrog* self, PlayState* play);                 // 0x27F8E0
void EnPametfrog_ClimbDownWall(EnPametfrog* self, PlayState* play);                // 0x30D154
void EnPametfrog_SetupFallInAir(EnPametfrog* self, PlayState* play);               // 0x37B6E4
void EnPametfrog_FallInAir(EnPametfrog* self, PlayState* play);                    // 0x279F78
void EnPametfrog_FallOnGround(EnPametfrog* self, PlayState* play);                 // 0x55D250
void EnPametfrog_PlayCutscene(EnPametfrog* self, PlayState* play);                 // 0x3E7694
void EnPametfrog_Damage(EnPametfrog* self, PlayState* play);                       // 0x3E967C
void EnPametfrog_Stun(EnPametfrog* self, PlayState* play);                         // 0x37FC10
void EnPametfrog_FallOffSnapper(EnPametfrog* self, PlayState* play);               // 0x556D4C
void EnPametfrog_CallSnapper(EnPametfrog* self, PlayState* play);                  // 0x54D08C
void EnPametfrog_SnapperSpawn(EnPametfrog* self, PlayState* play);                 // 0x33A738
void EnPametfrog_TransitionGekkoSnapper(EnPametfrog* self, PlayState* play);       // 0x3BA830
void EnPametfrog_ApplyDamageEffect(EnPametfrog* self, PlayState* play);            // 0x4B9F5C
void EnPametfrog_Update(Actor* thisx, PlayState* play);                            // 0x4A2560
void EnPametfrog_JumpToWall(EnPametfrog* self, PlayState* play);                   // 0x380AE8
void EnPametfrog_WallCrawl(EnPametfrog* self, PlayState* play);                    // 0x30D22C
void EnPametfrog_SetupWallCrawl(EnPametfrog* self);                                // 0x4150E8
void EnPametfrog_WallPause(EnPametfrog* self, PlayState* play);                    // 0x2CA2C4
s32 func_8086A2CC(EnPametfrog* self, struct CollisionPoly* floorPoly);             // 0x46FA48
void EnPametfrog_LandOnSnapper(EnPametfrog* self, PlayState* play);                // 0x33B3E0
void EnPametfrog_RearOnSnapperRise(EnPametfrog* self, PlayState* play);            // 0x305258
void EnPametfrog_RearOnSnapper(EnPametfrog* self, PlayState* play);                // 0x3052D0
void EnPametfrog_RearOnSnapperWave(EnPametfrog* self, PlayState* play);            // 0x53F11C
void EnPametfrog_SetupRearOnSnapper(EnPametfrog* self);                            // 0x4149C4

#ifdef __cplusplus
}
#endif

#endif
