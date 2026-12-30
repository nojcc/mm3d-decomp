// Epona and the other horses. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse/z_en_horse.h, as far as the functions that read it need.
#ifndef MM3D_Z_EN_HORSE_H
#define MM3D_Z_EN_HORSE_H

#include "global.h"

#define ENHORSE_ACTION_INACTIVE 1
#define ENHORSE_ACTION_FOLLOW_PLAYER 3
#define ENHORSE_ACTION_MOUNTED_IDLE 7
#define ENHORSE_ACTION_HBA 20 // mm's 19

#define ENHORSE_JUMPING (1 << 2)
#define ENHORSE_LAND2_SOUND (1 << 11)
#define ENHORSE_SANDDUST_SOUND (1 << 12)
#define ENHORSE_TURNING_TO_PLAYER (1 << 15)
#define ENHORSE_FLAG_19 (1 << 19)
#define ENHORSE_DRAW (1 << 27)
#define ENHORSE_FLAG_29 (1 << 29)

#define ENHORSE_ANIM_IDLE 0
#define ENHORSE_ANIM_WHINNY 1
#define ENHORSE_ANIM_REARING 3
#define ENHORSE_ANIM_WALK 4
#define ENHORSE_ANIM_TROT 5
#define ENHORSE_ANIM_GALLOP 7     // mm's 6
#define ENHORSE_ANIM_HIGH_JUMP 13 // mm's 8
#define ENHORSE_ANIM_9 9          // MM3D's own moving animation

#define HORSE_TYPE_EPONA 0
#define HORSE_TYPE_HNI 1
#define HORSE_TYPE_2 2

#define NA_SE_EV_HORSE_RUN 0x100025A
#define NA_SE_EV_KID_HORSE_RUN 0x1000299
#define NA_SE_EV_HORSE_GROAN 0x100026C
#define NA_SE_EV_HORSE_NEIGH 0x100025B
#define NA_SE_EV_KID_HORSE_LAND2 0x1000281
#define NA_SE_EV_KID_HORSE_SANDDUST 0x1000282

#define ENHORSE_ANIM_LINK_CHILD_00BDE0 ((struct AnimationHeader*)21) // mm's object_horse_link_child_Anim_00BDE0

// The block at 0x679120: EnHorse_Frozen counts the first byte (0x4F4B30), and the cutscene turn rate is 0x215.
typedef struct EnHorseCsParams {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ char unk_01[0x7];
    /* 0x08 */ s32 turnYaw; // EnHorse_Reverse converts the word from s32 (0x511f58)
    /* 0x0C */ char unk_0C[0x8];
    /* 0x14 */ f32 unk_14; // EnHorse_Spawn looks for the floor from this far above the spot
} EnHorseCsParams;

typedef struct EnHorse {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 action; // ENHORSE_ACTION_*: a byte here, where mm's is an s32
    /* 0x1F9 */ char unk_1F9[0x3];
    /* 0x1FC */ s32 noInputTimer;
    /* 0x200 */ s32 noInputTimerMax;
    /* 0x204 */ u8 type;       // HORSE_TYPE_*, the index of sAnimationHeaders
    /* 0x205 */ s8 objectSlot; // FUN_0039c234 waits for it
    /* 0x206 */ char unk_206[0x12];
    /* 0x218 */ SkelAnime skelAnime; // mm's skin.skelAnime
    /* 0x2A4 */ char unk_2A4[0x4];
    /* 0x2A8 */ char jointTable[0x548];
    /* 0x7F0 */ char morphTable[0x548];
    /* 0xD38 */ char unk_D38[0x1F0];
    /* 0xF28 */ u32 unk_F28; // MM3D's; the cutscene jump sets its low three bits and clears them on landing
    /* 0xF2C */ char unk_F2C[0x4];
    /* 0xF30 */ f32 unk_F30; // MM3D's; the root joint matrix's y when the cutscene jump starts
    /* 0xF34 */ char unk_F34[0x4];
    /* 0xF38 */ u32 stateFlags; // ENHORSE_*
    /* 0xF3C */ u32 unk_1EC;    // mm's name; bit 0x10 keeps the horse camera off
    /* 0xF40 */ char unk_F40[0xC];
    /* 0xF4C */ s16 unk_F4C; // MM3D's; EnHorse_Reverse's yaw when FUN_00474248 gives 1 or 2
    /* 0xF4E */ char unk_F4E[0xA];
    /* 0xF58 */ s32 playerControlled;
    /* 0xF5C */ u8 animIndex; // ENHORSE_ANIM_*
    /* 0xF5D */ char unk_F5D[0x3];
    /* 0xF60 */ f32 curFrame;
    /* 0xF64 */ s32 unk_F64;
    /* 0xF68 */ Vec3f unk_21C; // mm's names, after their offsets there
    /* 0xF74 */ Vec3f unk_228;
    /* 0xF80 */ s32 unk_230; // mm's name
    /* 0xF84 */ char unk_F84[0xC];
    /* 0xF90 */ void* postDrawFunc;
    /* 0xF94 */ char unk_F94[0xC];
    /* 0xFA0 */ s16 followTimer;
    /* 0xFA2 */ char unk_FA2[0x2];
    /* 0xFA4 */ u8 prevAction;
    /* 0xFA5 */ char unk_FA5[0xF];
    /* 0xFB4 */ u8 unk_FB4; // MM3D's; cleared by EnHorse_StartMountedIdle
    /* 0xFB5 */ char unk_FB5[0x3];
    /* 0xFB8 */ Vec2f curStick;
    /* 0xFC0 */ char unk_FC0[0x8];
    /* 0xFC8 */ f32 jumpStartY;
    /* 0xFCC */ ColliderCylinder collider1;
    /* 0x1024 */ ColliderCylinder collider2;
    /* 0x107C */ ColliderJntSph colliderJntSph;
    /* 0x109C */ char unk_109C[0x59];
    /* 0x10F5 */ u8 unk_10F5; // MM3D's; set when the cutscene jump lands
    /* 0x10F6 */ u8 unk_10F6; // MM3D's; set while the cutscene jumps
    /* 0x10F7 */ char unk_10F7[0x3];
    /* 0x10FA */ s16 unk_10FA; // MM3D's; cleared by EnHorse_StartMountedIdle
    /* 0x10FC */ char unk_10FC[0x6];
    /* 0x1102 */ u8 cutsceneAction;
    /* 0x1103 */ char unk_1103[0x1];
    /* 0x1104 */ u16 cutsceneFlags;
    /* 0x1106 */ char unk_1106[0x2];
    /* 0x1108 */ s32 inRace;
    /* 0x110C */ Actor* rider;
    /* 0x1110 */ char unk_1110[0x50];
    /* 0x1160 */ s32 cueId;
    /* 0x1164 */ char unk_1164[0x8];
    /* 0x116C */ s16 unk_3EC; // mm's name
    /* 0x116E */ char unk_116E[0xA];
    /* 0x1178 */ s32 cueChannel;
    /* 0x117C */ char unk_117C[0x4];
    /* 0x1180 */ s32 unk_538; // OBJ_UM_ANIM_*: the animation Obj_Um's cart asks of the horse pulling it
    /* 0x1184 */ char unk_1184[0x4];
    /* 0x1188 */ Vec3f unk_540; // mm's names, after their offsets there
    /* 0x1194 */ s32 unk_54C;
    /* 0x1198 */ s32 unk_550;
    /* 0x119C */ char unk_119C[0x4];
    /* 0x11A0 */ s32 unk_558;
    /* 0x11A4 */ s32 unk_55C;
    /* 0x11A8 */ s32 unk_560;
    /* 0x11AC */ s32 unk_564;
    /* 0x11B0 */ f32 unk_568;
    /* 0x11B4 */ char unk_11B4[0x4];
    /* 0x11B8 */ Vec3f banditPosition;
    /* 0x11C4 */ char unk_11C4[0xC];
    /* 0x11D0 */ s16 unk_588;
} EnHorse;

#ifdef __cplusplus
extern "C" {
#endif

extern EnHorseCsParams sEnHorseCsParams;             // 0x00679120
extern struct AnimationHeader* sEponaAnimations[];   // 0x006793E4, by ENHORSE_ANIM_*
extern struct AnimationHeader* sHniAnimations[];     // 0x00679434, by ENHORSE_ANIM_*
extern struct AnimationHeader** sAnimationHeaders[]; // 0x00679174, by type then ENHORSE_ANIM_*
extern f32 sPlaybackSpeeds[];                        // 0x00679188, by ENHORSE_ANIM_*
extern u8 sIdleAnimIndices[];                        // 0x0067914C, ENHORSE_ANIM_* bytes (mm's s32)
extern s32 gHorsePlayedEponasSong;                   // 0x00688580

void FUN_004d7220(PlayState* play, f32 arg1, Vec3f* pos); // 0x4D7220: where mm calls func_800B1598
void FUN_0051236c(EnHorse* self);                         // 0x51236C: where mm calls EnHorse_StartWalkingInterruptable
void FUN_00515590(EnHorse* self);                         // 0x515590
void FUN_003ede98(Vec2f* curStick, f32* stickMag, s16* angle);                                    // 0x3EDE98
void FUN_00515f40(EnHorse* self);                                                                 // 0x515F40
void EnHorse_Frozen(EnHorse* self, PlayState* play);                                              // 0x4F4A44
void EnHorse_MountedRearing(EnHorse* self, PlayState* play);                                      // 0x51044C
void FUN_0043594c(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                            // 0x43594C: cue 11
void EnHorse_StartMountedIdle(EnHorse* self);                                                     // 0x517224
void EnHorse_ResolveCollision(EnHorse* self, PlayState* play, CollisionPoly* colPoly);            // 0x4D8DB0
void EnHorse_StartMovingAnimation(EnHorse* self, u8 animIndex, f32 morphFrames, f32 startFrames); // 0x515CB8
s32 EnHorse_PlayerCanMove(EnHorse* self, PlayState* play);                                        // 0x3CEE44
void func_80883CB0(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                           // 0x299D04
void func_80883F98(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                           // 0x36CC68
void func_8088424C(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                           // 0x2696D4
void func_808843B4(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                           // 0x3DAB20
void func_808844E0(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                           // 0x3DABD4
void func_80884010(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                           // 0x3B0698
void FUN_004e7910(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                            // 0x4E7910
void FUN_0040636c(EnHorse* self, PlayState* play, CsCmdActorCue* cue);                            // 0x40636C: cue 12
f32 FUN_0023fecc(EnHorse* self);                                                                  // 0x23FECC: curFrame
void FUN_0032ce50(EnHorse* self, PlayState* play, CsCmdActorCue* cue); // 0x32CE50, a copy of func_8088424C
void EnHorse_IdleAnimSounds(EnHorse* self, PlayState* play);           // 0x4E2758
void EnHorse_PlayWalkingSound(EnHorse* self);                          // 0x45A258
void EnHorse_UpdateIngoHorseAnim(EnHorse* self);                       // 0x5091AC
void func_80884A40(EnHorse* self, PlayState* play);                    // 0x4B8630
void EnHorse_Idle(EnHorse* self, PlayState* play);                     // 0x4F4838
void EnHorse_Reverse(EnHorse* self, PlayState* play);                  // 0x511E58
s32 FUN_00474248(EnHorse* self, PlayState* play);                      // 0x474248
void EnHorse_UpdateHbaAnim(EnHorse* self);                             // 0x514E50
s32 EnHorse_Spawn(EnHorse* self, PlayState* play);                     // 0x4EA2C0
void EnHorse_SetFollowAnimation(EnHorse* self, PlayState* play);       // 0x50C348
void EnHorse_PlayIdleAnimation(EnHorse* self, u8 anim, f32 morphFrames, f32 startFrame); // 0x515DB0

static inline void func_8087C1C0(EnHorse* self) {
    if (self->type == HORSE_TYPE_2) {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
    } else {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
    }
}

static inline void EnHorse_RotateToPoint(EnHorse* self, PlayState* play, Vec3f* pos, s16 turnYaw) {
    Horse_RotateToPoint(&self->actor, pos, turnYaw);
}

static inline void EnHorse_StartMountedIdleResetAnim(EnHorse* self) {
    SkelAnime_SetCurFrame(&self->skelAnime, 0.0f);
    self->curFrame = 0.0f;
    self->unk_1EC &= ~0x400;
    EnHorse_StartMountedIdle(self);
    self->stateFlags &= ~ENHORSE_SANDDUST_SOUND;
}

// As mm's EnHorse_StartReversing, which mm's EnHorse_StartReversingInterruptable calls after clearing the same timers.
static inline void EnHorse_StartReversing(EnHorse* self) {
    self->action = 15;
    self->animIndex = ENHORSE_ANIM_WALK;
    self->unk_F64 = 0;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_LOOP, -3.0f);
}

#ifdef __cplusplus
}
#endif

#endif
