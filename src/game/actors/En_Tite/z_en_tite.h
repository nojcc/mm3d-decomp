// The Tektite actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tite/z_en_tite.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TITE_H
#define MM3D_Z_EN_TITE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum EnTiteParam {
    /* -4 */ ENTITE_MINUS_4 = -4,
    /* -3 */ ENTITE_MINUS_3,
    /* -2 */ ENTITE_MINUS_2,
    /* -1 */ ENTITE_MINUS_1,
    /*  0 */ ENTITE_MINUS_0
} EnTiteParam;

typedef enum EnTiteBodyPart {
    /* 0 */ ENTITE_BODYPART_0,
    /* 1 */ ENTITE_BODYPART_1,
    /* 2 */ ENTITE_BODYPART_2,
    /* 3 */ ENTITE_BODYPART_3,
    /* 4 */ ENTITE_BODYPART_4,
    /* 5 */ ENTITE_BODYPART_5,
    /* 6 */ ENTITE_BODYPART_6,
    /* 7 */ ENTITE_BODYPART_7,
    /* 8 */ ENTITE_BODYPART_8
} EnTiteBodyPart;
#define ENTITE_BODYPART_MAX 9
#define TATL_HINT_ID_BLUE_TEKTITE 0x46
#define OBJECT_TITE_LIMB_MAX 10 // MM3D's skeleton has 10 limbs (mm's 25)

// MM3D's: the animation player of the skeleton's model (its +0x98), as EnTite_Init drives it.
struct EnTiteAnimPlayer;
typedef struct EnTiteAnimPlayerVtbl {
    /* 0x00 */ void* unk_00[4];
    /* 0x10 */ void (*setAnimation)(struct EnTiteAnimPlayer* player, void* animation);
    /* 0x14 */ void* unk_14[2];
    /* 0x1C */ void (*setSpeed)(struct EnTiteAnimPlayer* player, f32 speed);
    /* 0x20 */ void (*setLoop)(struct EnTiteAnimPlayer* player, s32 loop);
    /* 0x24 */ void* unk_24[6];
    /* 0x3C */ void (*setFrame)(struct EnTiteAnimPlayer* player, f32 frame);
} EnTiteAnimPlayerVtbl;
typedef struct EnTiteAnimPlayer {
    /* 0x00 */ EnTiteAnimPlayerVtbl* vtbl;
} EnTiteAnimPlayer;
typedef struct EnTiteModel {
    /* 0x00 */ char unk_00[0x98];
    /* 0x98 */ EnTiteAnimPlayer* animPlayer;
} EnTiteModel;

struct EnTite;

typedef void (*EnTiteActionFunc)(struct EnTite*, PlayState*);

typedef struct EnTite {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[OBJECT_TITE_LIMB_MAX];
    /* 0x48C */ SkelJoint morphTable[OBJECT_TITE_LIMB_MAX];
    /* 0x694 */ EnTiteActionFunc actionFunc;
    /* 0x698 */ u8 unk_2B8;
    /* 0x699 */ u8 unk_2B9;
    /* 0x69A */ s8 unk_2BA;
    /* 0x69B */ u8 drawDmgEffType;
    /* 0x69C */ s16 unk_2BC;
    /* 0x69E */ s16 unk_2BE;
    /* 0x6A0 */ s32 updBgCheckInfoFlags;
    /* 0x6A4 */ f32 drawDmgEffAlpha;
    /* 0x6A8 */ f32 drawDmgEffScale;
    /* 0x6AC */ f32 drawDmgEffFrozenSteamScale;
    /* 0x6B0 */ Vec3f bodyPartsPos[ENTITE_BODYPART_MAX];
    /* 0x71C */ Vec3f unk_33C[ENTITE_BODYPART_MAX];
    /* 0x788 */ ColliderSphere collider;
} EnTite;

#define ENTITE_ANIM_00083C ((struct AnimationHeader*)4) // mm's object_tite_Anim_00083C, an index
#define ENTITE_ANIM_000C70 ((struct AnimationHeader*)2) // mm's object_tite_Anim_000C70, an index
#define ENTITE_ANIM_0012E4 ((struct AnimationHeader*)0) // mm's object_tite_Anim_0012E4, an index
#define ENTITE_ANIM_0004F8 ((struct AnimationHeader*)6) // mm's object_tite_Anim_0004F8, an index
#define ENTITE_ANIM_00069C ((struct AnimationHeader*)5) // mm's object_tite_Anim_00069C, an index
#define ENTITE_ANIM_000A14 1                            // mm's object_tite_Anim_000A14, the index FUN_00512ba4 takes
// The animation func_80894B2C plays (FUN_00515538, a 4-frame morph) where mm loops object_tite_Anim_0012E4.
#define ENTITE_ANIM_3 ((struct AnimationHeader*)3)

void func_80893A9C(EnTite* self, PlayState* play); // 0x4726FC
void func_80893ED4(EnTite* self);                  // 0x30B750
void func_808945EC(EnTite* self);                  // 0x44410C
void func_80894024(EnTite* self, PlayState* play); // 0x337C20
void func_80895738(EnTite* self, PlayState* play); // 0x2A6C50
void func_8089408C(EnTite* self, PlayState* play); // 0x2FDDF0
void func_8089484C(EnTite* self);                  // 0x33C728
void func_80894910(EnTite* self, PlayState* play); // 0x252E3C
void func_80893BCC(EnTite* self, PlayState* play); // 0x41A11C
void func_80895020(EnTite* self, PlayState* play); // 0x2F94BC
void func_80895640(EnTite* self, PlayState* play); // 0x252B04
void func_80893F30(EnTite* self, PlayState* play); // 0x56C4A0
void func_80894E0C(EnTite* self, PlayState* play); // 0x564F88
void func_808942B4(EnTite* self, PlayState* play); // 0x55A59C
void func_80894BC8(EnTite* self, PlayState* play); // 0x2784B8
void func_808945B4(EnTite* self, PlayState* play); // 0x2513DC
void func_80894638(EnTite* self, PlayState* play); // 0x33BA04
void func_80895E28(EnTite* self, PlayState* play); // 0x2C7974
void func_80894454(EnTite* self, PlayState* play); // 0x55C2BC
void func_808951B8(EnTite* self, PlayState* play); // 0x54E988
void func_80895424(EnTite* self, PlayState* play); // 0x252998
void func_80895D08(EnTite* self, PlayState* play); // 0x33C7E8
#define NA_SE_EN_TEKU_DEAD 0x10004D6
void EnTite_Init(Actor* thisx, PlayState* play);                                  // 0x36947C
void FUN_00369758(Actor* thisx, PlayState* play);                                 // 0x369758, mm's EnTite_Destroy
void func_80895A10(EnTite* self);                                                 // 0x444170
void func_80895AC0(EnTite* self, PlayState* play);                                // 0x33C938
void EnTite_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* limbMtx, Actor* thisx); // 0x3751F8

static inline s32 func_80893A34(EnTite* self, PlayState* play) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (SurfaceType_GetFloorType(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId) == FLOOR_TYPE_5)) {
        return true;
    }
    return false;
}

static inline s32 func_80893ADC(EnTite* self) {
    if ((self->actor.params == ENTITE_MINUS_2) && (self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        return true;
    }
    return false;
}

static inline s32 func_80893B10(EnTite* self) {
    Math_StepToF(&self->actor.velocity.y, 0.0f, 2.0f);
    return Math_StepToF(&self->actor.world.pos.y, (self->actor.world.pos.y + self->actor.depthInWater) - 1.0f, 2.0f);
}

static inline void func_80893B70(EnTite* self) {
    if (self->actor.params == ENTITE_MINUS_2) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER) {
            self->actor.gravity = 0.0f;
            func_80893B10(self);
        } else {
            self->actor.gravity = -1.0f;
        }
    }
}

static inline void func_80894414(EnTite* self) {
    FUN_0050f550(&self->skelAnime, ENTITE_ANIM_00069C);
    self->actionFunc = func_80894454;
}

static inline void func_808955E4(EnTite* self) {
    self->unk_2B9 = 0;
    self->actor.velocity.y = 13.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_LAST1_GROW_HEAD);
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = func_80895640;
}

#ifdef __cplusplus
}
#endif

#endif
