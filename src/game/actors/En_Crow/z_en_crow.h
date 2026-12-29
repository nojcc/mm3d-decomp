// The Guay. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Crow/z_en_crow.h, as far as
// the functions in this directory read it.
#ifndef MM3D_Z_EN_CROW_H
#define MM3D_Z_EN_CROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnCrow;

// mm's object_crow skeleton (assets/xml/objects/object_crow.xml).
typedef enum ObjectCrowLimb {
    /* 0 */ OBJECT_CROW_LIMB_NONE,
    /* 1 */ OBJECT_CROW_LIMB_ROOT,
    /* 2 */ OBJECT_CROW_LIMB_BODY,
    /* 3 */ OBJECT_CROW_LIMB_RIGHT_WING_BODY,
    /* 4 */ OBJECT_CROW_LIMB_RIGHT_WING_TIP,
    /* 5 */ OBJECT_CROW_LIMB_LEFT_WING_BODY,
    /* 6 */ OBJECT_CROW_LIMB_LEFT_WING_TIP,
    /* 7 */ OBJECT_CROW_LIMB_UPPER_TAIL,
    /* 8 */ OBJECT_CROW_LIMB_TAIL,
    /* 9 */ OBJECT_CROW_LIMB_MAX
} ObjectCrowLimb;

typedef enum GuayBodyPart {
    /* 0 */ GUAY_BODYPART_BODY,
    /* 1 */ GUAY_BODYPART_RIGHT_WING_TIP,
    /* 2 */ GUAY_BODYPART_LEFT_WING_TIP,
    /* 3 */ GUAY_BODYPART_TAIL,
    /* 4 */ GUAY_BODYPART_MAX
} GuayBodyPart;

typedef void (*EnCrowActionFunc)(struct EnCrow*, PlayState*);

typedef struct EnCrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x340];
    /* 0x5C4 */ EnCrowActionFunc actionFunc;
    /* 0x5C8 */ u8 drawDmgEffType;
    /* 0x5C9 */ char unk_5C9[0x1];
    /* 0x5CA */ s16 timer;
    /* 0x5CC */ s16 pitchTarget;
    /* 0x5CE */ s16 yawTarget;
    /* 0x5D0 */ ColliderJntSph collider;
    /* 0x5F0 */ char unk_5F0[0x50];
    /* 0x640 */ Vec3f bodyPartsPos[GUAY_BODYPART_MAX];
    /* 0x670 */ f32 drawDmgEffAlpha;
    /* 0x674 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x678 */ f32 drawDmgEffScale;
} EnCrow;

#define GUAY_TYPE_NORMAL 0

void EnCrow_Draw(Actor* thisx, PlayState* play);                              // 0x3CC8CC
void EnCrow_FlyIdle(EnCrow* self, PlayState* play);                           // 0x53B530
void EnCrow_Respawn(EnCrow* self, PlayState* play);                           // 0x2C78A4
void EnCrow_TurnAway(EnCrow* self, PlayState* play);                          // 0x27B46C
void EnCrow_SetupFlyIdle(EnCrow* self);                                       // 0x2C2EB4
void EnCrow_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x375144
s32 FUN_00375060(PlayState* play, s32 limbIndex, MtxF* mtx,
                 EnCrow* self);                   // 0x375060: where mm has EnCrow_OverrideLimbDraw
void FUN_0055478c(EnCrow* self, PlayState* play); // 0x55478C: the action EnCrow_Draw fades it in

#ifdef __cplusplus
}
#endif

#endif
