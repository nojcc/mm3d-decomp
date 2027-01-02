// The aliens' night actors. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.h, as far as it is used.
#ifndef MM3D_Z_EN_INVADEPOH_H
#define MM3D_Z_EN_INVADEPOH_H

#include "global.h"

#define ALIEN_COUNT 8
#define ALIEN_STATE_FLAG_ACTIVE (1 << 0)
#define INVASION_STATE_ACTIVE 2 // mm's InvasionState

typedef struct EnInvadepohFaceFrames {
    /* 0x0 */ s8* texIndex;
    /* 0x4 */ s8 count;
} EnInvadepohFaceFrames;

typedef struct EnInvadepohFaceAnimBase {
    /* 0x0 */ s8 type;
    /* 0x4 */ EnInvadepohFaceFrames* frames;
} EnInvadepohFaceAnimBase; // size = 0x8

typedef struct EnInvadepohFaceAnimInfo {
    /* 0x0 */ EnInvadepohFaceAnimBase** animations;
    /* 0x4 */ s8 type;
    /* 0x8 */ EnInvadepohFaceAnimBase* curAnim;
    /* 0xC */ s16 delayTimer;
    /* 0xE */ s8 curFrame;
    /* 0xF */ s8 curTexIndex;
} EnInvadepohFaceAnimInfo; // size = 0x10

typedef struct EnInvadepohModelInfo {
    /* 0x00 */ EnInvadepohFaceAnimInfo eyeAnim;
    /* 0x10 */ EnInvadepohFaceAnimInfo mouthAnim;
    /* 0x20 */ Vec3s headRot;
    /* 0x26 */ Vec3s headRotTarget;
    /* 0x2C */ s16 headRotMaxStep;
    /* 0x30 */ f32 headRotStepScale;
    /* 0x34 */ f32 torsoRotScaleY;
    /* 0x38 */ f32 torsoRotScaleTargetY;
    /* 0x3C */ f32 torsoRotScaleStepY;
    /* 0x40 */ s16 torsoRotX;
    /* 0x42 */ s16 torsoTargetRotX;
    /* 0x44 */ f32 torsoRotStepScale;
    /* 0x48 */ s16 torsoRotMaxStep;
} EnInvadepohModelInfo; // size = 0x4C

typedef enum SilentRomaniStareState {
    /* 0 */ SILENT_ROMANI_STARE_STATE_STARE_AT_NEARBY_PLAYER,
    /* 1 */ SILENT_ROMANI_STARE_STATE_STARE_RANDOM_FAST,
    /* 2 */ SILENT_ROMANI_STARE_STATE_STARE_RANDOM_MEDIUM,
    /* 3 */ SILENT_ROMANI_STARE_STATE_STARE_RANDOM_SLOW,
    /* 4 */ SILENT_ROMANI_STARE_STATE_MAX
} SilentRomaniStareState;

struct EnInvadepoh;

typedef void (*EnInvadepohActionFunc)(struct EnInvadepoh*, PlayState*);

// mm's EnInvadepoh as MM3D lays it out, as far as the functions here read it. Each field
// declared here from timer to silentRomaniStareState is 0xC10 above its place in mm; dogTargetPoint is 0xC58 above.
typedef struct EnInvadepoh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xA28];
    /* 0xCB0 */ FaceAnimations faceAnims; // MM3D's
    /* 0xEA0 */ s8 isAnimFinished;        // what FUN_004cfab0 returns (0x501FD0's 0x502068)
    /* 0xEA1 */ char unk_EA1[0x3];
    /* 0xEA4 */ ColliderCylinder collider;
    /* 0xEFC */ EnInvadepohActionFunc actionFunc;
    /* 0xF00 */ s16 timer;
    /* 0xF02 */ char unk_F02[0x2];
    /* 0xF04 */ s8 objectSlot;
    /* 0xF05 */ char unk_F05[0xF];
    /* 0xF14 */ s16 angle;
    /* 0xF16 */ char unk_F16[0x2];
    /* 0xF18 */ s8 endPoint;
    /* 0xF19 */ s8 currentPoint;
    /* 0xF1A */ s8 pathStep;
    /* 0xF1B */ char unk_F1B[0x19];
    /* 0xF34 */ EnInvadepohModelInfo modelInfo;
    /* 0xF80 */ s16 shapeAngularVelocityY;
    /* 0xF82 */ char unk_F82[0x2];
    /* 0xF84 */ s8 silentRomaniStareState; // SILENT_ROMANI_STARE_STATE_*
    /* 0xF85 */ char unk_F85[0x8F];
    /* 0x1014 */ s8 dogTargetPoint; // (0x3EA968)
    /* 0x1015 */ char unk_1015[0x3];
} EnInvadepoh; // size = 0x1018 (0x679F44, in the profile)

#ifdef __cplusplus
extern "C" {
#endif

void FUN_004f8064(EnInvadepoh* self, PlayState* play); // 0x4F8064, mm's EnInvadepoh_InvasionHandler_IntroCutscene
void FUN_00381730(EnInvadepoh* self, PlayState* play); // 0x381730, mm's EnInvadepoh_InvasionHandler_Handle
void FUN_0033440c(EnInvadepoh* self, PlayState* play);         // 0x33440C, mm's EnInvadepoh_Romani_Destroy
void FUN_00445cb8(EnInvadepoh* self, PlayState* play);         // 0x445CB8, mm's EnInvadepoh_SilentRomani_Idle
void FUN_004d2f84(EnInvadepoh* self);                          // 0x4D2F84, mm's EnInvadepoh_SilentRomani_SetupIdle
void EnInvadepoh_Dog_SetupWalk(EnInvadepoh* self);             // 0x4AFADC
void EnInvadepoh_Dog_Walk(EnInvadepoh* self, PlayState* play); // 0x3EA8B0
void EnInvadepoh_Dog_SetupRun(EnInvadepoh* self);              // 0x4915BC
void FUN_003beb18(EnInvadepoh* self, PlayState* play);         // 0x3BEB18, mm's EnInvadepoh_Dog_Run
void FUN_004af9b8(EnInvadepoh* self, PlayState* play);         // 0x4AF9B8, mm's EnInvadepoh_Dog_Bark
void EnInvadepoh_Dog_Jump(EnInvadepoh* self, PlayState* play); // 0x2CE9A0
s32 FUN_00508088(EnInvadepoh* self, PlayState* play);          // 0x508088, mm's EnInvadepoh_Dog_MoveAlongPath

// mm's; the game has it only inlined (0x2CE9BC, 0x4AFA0C).
static inline void EnInvadepoh_Dog_Move(EnInvadepoh* self, PlayState* play) {
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 30.0f, 15.0f, 0.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.world.rot.y, 3, 0x1F40, 0x64);
}

#ifdef __cplusplus
}
#endif

typedef void (*EnInvadepohFaceAnimFunc)(EnInvadepohFaceAnimInfo*, EnInvadepohFaceAnimBase**);

// The file's own data from 0x679F58. Six functions reach it from there (0x4AFABC and 0x4E2F7C among them).
typedef struct EnInvadepohStatics {
    /* 0x00 */ char unk_00[0x20];               // D_00679F64 is part of it
    /* 0x20 */ EnInvadepoh* closestAlienThreat; // mm's sClosestAlienThreat, set each frame (0x4E2DA8)
} EnInvadepohStatics;

extern EnInvadepohStatics D_00679F58;

extern EnInvadepohFaceAnimFunc D_0067A0A0[]; // mm's sFaceAnimUpdateFuncs, by the animation's type

#endif
