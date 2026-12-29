// The Eyegore. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Egol/z_en_egol.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_EGOL_H
#define MM3D_Z_EN_EGOL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEgol;

typedef void (*EnEgolActionFunc)(struct EnEgol*, PlayState*);

typedef struct {
    /* 0x00 */ u8 isActive;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ s16 alpha;
    /* 0x12 */ s16 timer;
    /* 0x14 */ s16 type;
    /* 0x18 */ Vec3f velocity;
    /* 0x24 */ Vec3f accel;
    /* 0x30 */ Vec3s rot;
    /* 0x38 */ f32 scale;
} EnEgolEffect; // size = 0x3C

#define EYEGORE_EFFECT_COUNT 100

typedef enum EyegoreAction {
    /*  0 */ EYEGORE_ACTION_WAIT,
    /*  1 */ EYEGORE_ACTION_STAND,
    /*  2 */ EYEGORE_ACTION_WALK,
    /*  3 */ EYEGORE_ACTION_RETREAT,
    /*  4 */ EYEGORE_ACTION_LASER,
    /*  5 */ EYEGORE_ACTION_SLAM,
    /*  6 */ EYEGORE_ACTION_PUNCH,
    /*  7 */ EYEGORE_ACTION_SLAM_WAIT,
    /*  8 */ EYEGORE_ACTION_STUNNED,
    /*  9 */ EYEGORE_ACTION_STUN_END,
    /* 10 */ EYEGORE_ACTION_SLAM_END,
    /* 11 */ EYEGORE_ACTION_DAMAGED,
    /* 12 */ EYEGORE_ACTION_STOP,
    /* 13 */ EYEGORE_ACTION_DYING,
    /* 14 */ EYEGORE_ACTION_DEAD
} EyegoreAction;

typedef enum EyegoreEffectType {
    /* 0 */ EYEGORE_EFFECT_IMPACT,
    /* 1 */ EYEGORE_EFFECT_PIECE_LARGE,
    /* 2 */ EYEGORE_EFFECT_PIECE_SMALL,
    /* 3 */ EYEGORE_EFFECT_DEBRIS
} EyegoreEffectType;

typedef enum EyegoreAnimation {
    /*  0 */ EYEGORE_ANIM_STAND,
    /*  1 */ EYEGORE_ANIM_WALK,
    /*  2 */ EYEGORE_ANIM_SLAM,
    /*  3 */ EYEGORE_ANIM_SLAM_WAIT,
    /*  4 */ EYEGORE_ANIM_SLAM_END,
    /*  5 */ EYEGORE_ANIM_DAMAGED,
    /*  6 */ EYEGORE_ANIM_DEATH,
    /*  7 */ EYEGORE_ANIM_LASER,
    /*  8 */ EYEGORE_ANIM_LASER_END, // unused
    /*  9 */ EYEGORE_ANIM_STUNNED,
    /* 10 */ EYEGORE_ANIM_STUN_END,
    /* 11 */ EYEGORE_ANIM_RETREAT,
    /* 12 */ EYEGORE_ANIM_SIT,
    /* 13 */ EYEGORE_ANIM_LEFT_PUNCH,
    /* 14 */ EYEGORE_ANIM_RIGHT_PUNCH,
    /* 15 */ EYEGORE_ANIM_15,
    /* 16 */ EYEGORE_ANIM_16 // MM3D only: EnEgol_SetupStop plays it after EYEGORE_ANIM_WALK
} EyegoreAnimation;

typedef struct EnEgol {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x8F0];
    /* 0xB74 */ void* unk_B74;
    /* 0xB78 */ void* unk_B78[10];
    /* 0xBA0 */ void* unk_BA0[10];
    /* 0xBC8 */ void* unk_BC8[10];
    /* 0xBF0 */ void* unk_BF0[10];
    /* 0xC18 */ void* unk_C18;
    /* 0xC1C */ EnEgolActionFunc actionFunc;
    /* 0xC20 */ Path* path;
    /* 0xC24 */ s16 waypoint;
    /* 0xC26 */ s16 action;
    /* 0xC28 */ s16 waitTimer;
    /* 0xC2A */ char unk_C2A[0x2];
    /* 0xC2C */ s16 headRot;
    /* 0xC2E */ char unk_C2E[0x98];
    /* 0xCC6 */ s16 pathIndex;
    /* 0xCC8 */ s32 animIndex;
    /* 0xCCC */ u8 isRetreating;
    /* 0xCCD */ char unk_CCD[0x3];
    /* 0xCD0 */ f32 animEndFrame;
    /* 0xCD4 */ f32 wakeupRange;
    /* 0xCD8 */ char unk_CD8[0x14];
    /* 0xCEC */ s16 actionTimer;
    /* 0xCEE */ char unk_CEE[0x2];
    /* 0xCF0 */ s32 laserCount;
    /* 0xCF4 */ char unk_CF4[0xC];
    /* 0xD00 */ s32 hitPlayer;
    /* 0xD04 */ char unk_D04[0x48];
    /* 0xD4C */ Vec3f leftFootPos;
    /* 0xD58 */ Vec3f rightFootPos;
    /* 0xD64 */ Vec3f leftHandPos;
    /* 0xD70 */ Vec3f rightHandPos;
    /* 0xD7C */ Vec3f waypointPos;
    /* 0xD88 */ char unk_D88[0x20];
    /* 0xDA8 */ EnEgolEffect effects[EYEGORE_EFFECT_COUNT];
    /* 0x2518 */ ColliderJntSph bodyCollider;
    /* 0x2538 */ char unk_2538[0x1E0];
    /* 0x2718 */ ColliderJntSph eyeCollider;
    /* 0x2738 */ char unk_2738[0x50];
    /* 0x2788 */ ColliderQuad laserCollider;
    /* 0x2808 */ char unk_2808[0x4];
    /* 0x280C */ s16 subCamId;
    /* 0x280E */ char unk_280E[0x6];
    /* 0x2814 */ f32 subCamFovTarget;
    /* 0x2818 */ char unk_2818[0x3C];
} EnEgol; // size = 0x2854; mm's offsets + 0x974 up to bodyCollider, + 0x9E4 from subCamId on

void EnEgol_FootstepEffects(EnEgol* self, PlayState* play, f32 leftFootFrame, f32 rightFootFrame); // 0x248B3C
void EnEgol_ChangeAnim(EnEgol* self, s32 animIndex);                                               // 0x2F76A8
void EnEgol_Retreat(EnEgol* self, PlayState* play);                                                // 0x2F7F8C
void EnEgol_SetupStop(EnEgol* self);                                                               // 0x30AC58
void EnEgol_Stop(EnEgol* self, PlayState* play);                                                   // 0x56AB64
void EnEgol_Wait(EnEgol* self, PlayState* play);                                                   // 0x337A00
void EnEgol_Stand(EnEgol* self, PlayState* play);                                                  // 0x255C4C
void EnEgol_SetupWalk(EnEgol* self);                                                               // 0x30CD64
void EnEgol_Walk(EnEgol* self, PlayState* play);                                                   // 0x574938
void EnEgol_SlamWait(EnEgol* self, PlayState* play);                                               // 0x37A2BC
void EnEgol_SlamEnd(EnEgol* self, PlayState* play);                                                // 0x37CDDC
void EnEgol_Death(EnEgol* self, PlayState* play);                                                  // 0x551C14
void EnEgol_SpawnEffect(EnEgol* self, Vec3f* pos, Vec3s* rot, s16 lifetime, f32 scale, s16 type);  // 0x3331D4
void EnEgol_DestroyBlocks(EnEgol* self, PlayState* play, Vec3f* pos1, Vec3f* pos2);                // 0x46A6D8

#ifdef __cplusplus
}
#endif

#endif
