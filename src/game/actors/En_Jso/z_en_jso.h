// The Garo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Jso/z_en_jso.h, with MM3D's layout (EnJso_Init, EnJso_PostLimbDraw): 20 afterimage
// skeletons and their models, joint and morph tables of 0x34-byte SkelJoints, and a second afterimage table.
#ifndef MM3D_Z_EN_JSO_H
#define MM3D_Z_EN_JSO_H

#include "global.h"
#include "unk_17f1f4.h"
#include "game/actors/En_Encount3/z_en_encount3.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJso;

typedef void (*EnJsoActionFunc)(struct EnJso*, PlayState*);

#define EN_JSO_GET_HINT_TYPE(thisx) ((thisx)->params)

#define EN_JSO_BODYPART_MAX 12
#define EN_JSO_AFTERIMAGE_COUNT 20
#define EN_JSO_LIMB_COUNT 19 // MM3D's skeleton (EnJso_Init)

typedef struct EnJso {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ SkelAnime afterimageSkelAnime[EN_JSO_AFTERIMAGE_COUNT]; // MM3D's
    /* 0x0D74 */ Unk1D7194* afterimageModels[EN_JSO_AFTERIMAGE_COUNT];   // MM3D's
    /* 0x0DC4 */ SkelJoint jointTable[EN_JSO_LIMB_COUNT];
    /* 0x11A0 */ SkelJoint morphTable[EN_JSO_LIMB_COUNT];
    /* 0x157C */ EnJsoActionFunc actionFunc;
    /* 0x1580 */ s16 action;
    /* 0x1582 */ s16 circlingAngle;
    /* 0x1584 */ s16 circlingAngularVelocity;
    /* 0x1586 */ s16 attackMovementTimer;
    /* 0x1588 */ char unk_1588[0x2];
    /* 0x158A */ s16 attackTimer;
    /* 0x158C */ s16 timer;
    /* 0x158E */ s16 isGuarding;
    /* 0x1590 */ s16 isPlayerLockedOn;
    /* 0x1592 */ s16 isAttacking;
    /* 0x1594 */ Vec3s robeRightRot;
    /* 0x159A */ Vec3s targetRobeRightRot;
    /* 0x15A0 */ Vec3s rightArmRot;
    /* 0x15A6 */ Vec3s targetRightArmRot;
    /* 0x15AC */ s16 drawDmgEffAlpha;
    /* 0x15AE */ s16 drawDmgEffType;
    /* 0x15B0 */ f32 drawDmgEffScale;
    /* 0x15B4 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x15B8 */ Vec3f bodyPartsPos[EN_JSO_BODYPART_MAX];
    /* 0x1648 */ s16 bodyPartIndex;
    /* 0x164A */ s16 disableAnimations;
    /* 0x164C */ s16 textIndex;
    /* 0x164E */ s16 hintType;
    /* 0x1650 */ u8 disableBlure;
    /* 0x1651 */ u8 swordState;
    /* 0x1652 */ u8 slashHitSomething;
    /* 0x1653 */ char unk_1653[0x1];
    /* 0x1654 */ f32 animEndFrame;
    /* 0x1658 */ f32 scale;
    /* 0x165C */ char unk_165C[0x4];
    /* 0x1660 */ ColliderCylinder bodyCollider;
    /* 0x16B8 */ ColliderQuad rightSwordCollider;
    /* 0x1738 */ ColliderQuad leftSwordCollider;
    /* 0x17B8 */ s32 rightSwordBlureIndex;
    /* 0x17BC */ s32 leftSwordBlureIndex;
    /* 0x17C0 */ s16 afterimageIndex;
    /* 0x17C4 */ s32 afterimageCount;
    /* 0x17C8 */ s16 csId;
    /* 0x17CC */ u32 cutsceneTimer;
    /* 0x17D0 */ s16 cutsceneState;
    /* 0x17D2 */ s16 subCamId;
    /* 0x17D4 */ char unk_17D4[0x4];
    /* 0x17D8 */ Vec3f subCamEye;
    /* 0x17E4 */ Vec3f subCamAt;
    /* 0x17F0 */ Vec3f subCamUp;
    /* 0x17FC */ Vec3f subCamEyeNext;
    /* 0x1808 */ Vec3f subCamAtNext;
    /* 0x1814 */ char unk_1814[0x10];
    /* 0x1824 */ s16 introCsType;
    /* 0x1828 */ Vec3f afterimagePos[EN_JSO_AFTERIMAGE_COUNT];
    /* 0x1918 */ Vec3s afterimageRot[EN_JSO_AFTERIMAGE_COUNT];
    /* 0x1990 */ SkelJoint afterimageJointTable[EN_JSO_AFTERIMAGE_COUNT][EN_JSO_LIMB_COUNT];
    /* 0x66C0 */ SkelJoint afterimageMorphTable[EN_JSO_AFTERIMAGE_COUNT][EN_JSO_LIMB_COUNT]; // MM3D's
    /* 0xB3F0 */ char unk_B3F0[0x6];
    /* 0xB3F6 */ u8 unk_B3F6; // MM3D's: EnJso_FallDownAndTalk sets it on its animation's frame 8
    /* 0xB3F7 */ char unk_B3F7[0x1];
    /* 0xB3F8 */ Vec3f knockbackVelocity;
    /* 0xB404 */ char unk_B404[0x4]; // MM3D's: EnJso_PostLimbDraw hands its address to FUN_004a27b4
    /* 0xB408 */ s32 unk_B408;       // MM3D's: EnJso_FallDownAndTalk talks only once it is set
} EnJso;                             // size = 0xB40C

#define EN_JSO_ACTION_INTRO_CUTSCENE 0
#define EN_JSO_ACTION_REAPPEAR 1
#define EN_JSO_ACTION_CIRCLE_PLAYER 2
#define EN_JSO_ACTION_GUARD 3
#define EN_JSO_ACTION_SPIN_BEFORE_ATTACK 4
#define EN_JSO_ACTION_DASH_ATTACK 5
#define EN_JSO_ACTION_SLASH 6
#define EN_JSO_ACTION_WAIT_AFTER_SLASH 7
#define EN_JSO_ACTION_STUNNED 8
#define EN_JSO_ACTION_KNOCKED_BACK 9
#define EN_JSO_ACTION_COWER 10
#define EN_JSO_ACTION_DAMAGED 11
#define EN_JSO_ACTION_JUMP_BACK 12
#define EN_JSO_ACTION_DEAD 13
#define EN_JSO_ACTION_FALL_DOWN_AND_TALK 14

#define EN_JSO_INTRO_SCALE_UP 3

// MM3D's animation table has a 13th entry (index 24 of the object) after mm's 12.
#define EN_JSO_ANIM_APPEAR 0
#define EN_JSO_ANIM_IDLE 1
#define EN_JSO_ANIM_BOUNCE 2
#define EN_JSO_ANIM_GUARD 3
#define EN_JSO_ANIM_DASH_ATTACK 4
#define EN_JSO_ANIM_SLASH_START 5
#define EN_JSO_ANIM_SLASH_LOOP 6
#define EN_JSO_ANIM_KNOCKED_BACK 7
#define EN_JSO_ANIM_COWER 8
#define EN_JSO_ANIM_DAMAGED 9
#define EN_JSO_ANIM_JUMP_BACK 10
#define EN_JSO_ANIM_FALL_DOWN 11
#define EN_JSO_ANIM_12 12 // MM3D's 13th: EnJso_TellHint starts it when the fall ends
#define EN_JSO_ANIM_MAX 13

// hintType's values
#define EN_JSO_HINT_FREEZE_OCTOROKS 0
#define EN_JSO_HINT_FLATS_LOCATION 1
#define EN_JSO_HINT_VARIABLE_1 2
#define EN_JSO_HINT_VARIABLE_2 3
#define EN_JSO_HINT_VARIABLE_3 4
#define EN_JSO_HINT_VARIABLE_4 5
#define EN_JSO_HINT_DANCING_REDEADS 6
#define EN_JSO_HINT_DESTRUCTIBLE_CEILING_IN_CASTLE 7
#define EN_JSO_HINT_SECOND_ENTRANCE_TO_CASTLE 8
#define EN_JSO_HINT_KING_WEAK_TO_MIRROR_SHIELD 9

// The object's animations by index (MM3D's sAnimations).
#define OBJECT_JSO_ANIM_APPEAR ((struct AnimationHeader*)0x13)
#define OBJECT_JSO_ANIM_IDLE ((struct AnimationHeader*)0x14)
#define OBJECT_JSO_ANIM_BOUNCE ((struct AnimationHeader*)0x16)
#define OBJECT_JSO_ANIM_GUARD ((struct AnimationHeader*)0x08)
#define OBJECT_JSO_ANIM_DASH_ATTACK ((struct AnimationHeader*)0x02)
#define OBJECT_JSO_ANIM_SLASH_START ((struct AnimationHeader*)0x03)
#define OBJECT_JSO_ANIM_SLASH_LOOP ((struct AnimationHeader*)0x01)
#define OBJECT_JSO_ANIM_KNOCKED_BACK ((struct AnimationHeader*)0x0B)
#define OBJECT_JSO_ANIM_COWER ((struct AnimationHeader*)0x12)
#define OBJECT_JSO_ANIM_DAMAGED ((struct AnimationHeader*)0x07)
#define OBJECT_JSO_ANIM_JUMP_BACK ((struct AnimationHeader*)0x04)
#define OBJECT_JSO_ANIM_FALL_DOWN ((struct AnimationHeader*)0x0A)
#define OBJECT_JSO_ANIM_18 ((struct AnimationHeader*)0x18)

#define EN_JSO_SWORD_STATE_BOTH_DRAWN 0
#define EN_JSO_SWORD_STATE_KNOCKED_OUT_OF_HANDS 1
#define EN_JSO_SWORD_STATE_RIGHT_DRAWN 2
#define EN_JSO_SWORD_STATE_LEFT_DRAWN 3
#define EN_JSO_SWORD_STATE_NONE_DRAWN 5

// MM3D's limb indices of the swords (as mm's GARO_LIMB_LEFT_SWORD and GARO_LIMB_RIGHT_SWORD).
#define EN_JSO_LIMB_LEFT_SWORD 4
#define EN_JSO_LIMB_RIGHT_SWORD 6

#define NA_SE_EN_ANSATSUSYA_SWORD 0x100062F // SFX_FLAG folded in

void EnJso_Init(Actor* thisx, PlayState* play);                                   // 0x322BA8
void EnJso_Destroy(Actor* thisx, PlayState* play);                                // 0x322F8C
void EnJso_Update(Actor* thisx, PlayState* play);                                 // 0x266FF0
void EnJso_IntroCutscene(EnJso* self, PlayState* play);                           // 0x33D4FC
void EnJso_DashAttack(EnJso* self, PlayState* play);                              // 0x557520
void EnJso_SpinBeforeAttack(EnJso* self, PlayState* play);                        // 0x2A6F88
void EnJso_ChangeAnim(EnJso* self, s32 animIndex);                                // 0x2F7588
void EnJso_SetupReappear(EnJso* self, PlayState* play);                           // 0x37E91C
void EnJso_Reappear(EnJso* self, PlayState* play);                                // 0x27E258
void EnJso_SetupCirclePlayer(EnJso* self, PlayState* play);                       // 0x30CD10
void EnJso_CirclePlayer(EnJso* self, PlayState* play);                            // 0x5745C4
void EnJso_Slash(EnJso* self, PlayState* play);                                   // 0x275808
void EnJso_WaitAfterSlash(EnJso* self, PlayState* play);                          // 0x37B034
void EnJso_KnockedBack(EnJso* self, PlayState* play);                             // 0x3BD19C
void EnJso_Guard(EnJso* self, PlayState* play);                                   // 0x251B88
void EnJso_Cower(EnJso* self, PlayState* play);                                   // 0x4C44AC
void EnJso_Damaged(EnJso* self, PlayState* play);                                 // 0x27A810
void EnJso_SetupJumpBack(EnJso* self);                                            // 0x2F7BB8
void EnJso_JumpBack(EnJso* self, PlayState* play);                                // 0x54C1F8
void EnJso_FallDownAndTalk(EnJso* self, PlayState* play);                         // 0x30A5AC
void EnJso_TellHint(EnJso* self, PlayState* play);                                // 0x49038C
void EnJso_BurstIntoFlames(EnJso* self, PlayState* play);                         // 0x551264
void EnJso_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x361C34

static inline void EnJso_SetupFallDownAndTalk(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_FALL_DOWN);
    self->textIndex = 2;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_NPC);
    self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
    self->action = EN_JSO_ACTION_FALL_DOWN_AND_TALK;
    self->actionFunc = EnJso_FallDownAndTalk;
}

static inline void EnJso_SetupKnockedBack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_KNOCKED_BACK);
    self->actor.speed = 0.0f;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    self->timer = 45;
    self->action = EN_JSO_ACTION_KNOCKED_BACK;
    self->actionFunc = EnJso_KnockedBack;
}

#ifdef __cplusplus
}
#endif

#endif
