// The Gekko and its big jelly. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.h, as far as it is used, at MM3D's offsets.
#ifndef MM3D_Z_EN_BIGSLIME_H
#define MM3D_Z_EN_BIGSLIME_H

#include "global.h"

#define BIGSLIME_NUM_RING_FACES 12
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"    // GEKKO_BODYPART_MAX, as mm's
#define BIGSLIME_NUM_VTX 162                            // Number of vertices
#define BIGSLIME_RADIUS_F 1000.0f                       // Radius of reference sphere float
#define BIGSLIME_NUM_ICE_SHARD (BIGSLIME_NUM_VTX + 150) // mm's: 10 for each of the 15 minislimes on top

#define GBT_ROOM_5_CENTER_X 1338.0f
#define GBT_ROOM_5_CENTER_Y -390.0f
#define GBT_ROOM_5_CENTER_Z -2492.0f
#define GBT_ROOM_5_MIN_X (GBT_ROOM_5_CENTER_X - 480.0f)
#define GBT_ROOM_5_MAX_X (GBT_ROOM_5_CENTER_X + 480.0f)
#define GBT_ROOM_5_MIN_Y (GBT_ROOM_5_CENTER_Y - 300.0f)
#define GBT_ROOM_5_MAX_Y (GBT_ROOM_5_CENTER_Y + 300.0f)
#define GBT_ROOM_5_MIN_Z (GBT_ROOM_5_CENTER_Z - 480.0f)
#define GBT_ROOM_5_MAX_Z (GBT_ROOM_5_CENTER_Z + 480.0f)

typedef struct EnBigslimeIceShardEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ s16 isEnabled;
    /* 0x1A */ Vec3s rot;
    /* 0x20 */ f32 scale;
} EnBigslimeIceShardEffect; // size = 0x24

struct EnBigslime;
struct EnMinislime;

typedef void (*EnBigslimeActionFunc)(struct EnBigslime*, PlayState*);

// MM3D keeps the vertices in the actor, as floats, where mm has file-level arrays of Vtx.
typedef struct EnBigslime {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ SkelAnime skelAnime;
    /* 0x0284 */ EnBigslimeActionFunc actionFunc;
    /* 0x0288 */ EnBigslimeActionFunc actionFuncStored;
    /* 0x028C */ char unk_028C[0x889];
    /* 0x0B15 */ u8 dynamicVtxState; // Toggles between two states of dynamic Vtx
    /* 0x0B16 */ u8 isAnimFinished;
    /* 0x0B17 */ char unk_0B17[0x1];
    /* 0x0B18 */ u8 shockwaveAlpha;
    /* 0x0B19 */ u8 gekkoDrawDmgEffType;
    /* 0x0B1A */ s16 gekkoYaw;
    /* 0x0B1C */ s16 csId;
    union { // mm's union of timers
        /* 0x0B1E */ s16 damageSpinTimer;
        /* 0x0B1E */ s16 jumpTimer;
        /* 0x0B1E */ s16 noticeTimer;
        /* 0x0B1E */ s16 throwPlayerTimer;
        /* 0x0B1E */ s16 isInitJump;
        /* 0x0B1E */ s16 riseCounter;
    };
    /* 0x0B20 */ char unk_0B20[0x2];
    /* 0x0B22 */ s16 stunTimer;
    /* 0x0B24 */ s16 freezeTimer;
    /* 0x0B26 */ char unk_0B26[0x4];
    /* 0x0B2A */ s16 subCamId;
    /* 0x0B2C */ s16 subCamYawGrabPlayer;
    /* 0x0B2E */ char unk_0B2E[0x4];
    /* 0x0B32 */ Vec3s gekkoRot;
    /* 0x0B38 */ Vec3f gekkoPosOffset;
    /* 0x0B44 */ Vec3f gekkoProjectedPos;
    /* 0x0B50 */ Vec3f frozenPos;
    /* 0x0B5C */ Vec3f gekkoBodyPartsPos[GEKKO_BODYPART_MAX];
    /* 0x0BEC */ f32 gekkoDrawDmgEffAlpha;
    /* 0x0BF0 */ f32 gekkoDrawDmgEffScale;
    /* 0x0BF4 */ f32 gekkoDrawDmgEffFrozenSteamScale;
    /* 0x0BF8 */ char unk_0BF8[0x4];
    /* 0x0BFC */ f32 vtxSurfacePerturbation[BIGSLIME_NUM_VTX];
    /* 0x0E84 */ char unk_0E84[0x8];
    /* 0x0E8C */ f32 shockwaveScale;
    /* 0x0E90 */ ColliderCylinder gekkoCollider;
    /* 0x0EE8 */ ColliderCylinder bigslimeCollider[BIGSLIME_NUM_RING_FACES];
    /* 0x1308 */ char unk_1308[0x3C];
    /* 0x1344 */ struct EnMinislime* minislimeToThrow;
    /* 0x1348 */ EnBigslimeIceShardEffect iceShardEffect[BIGSLIME_NUM_ICE_SHARD];
    /* 0x3F28 */ u8 unk_3F28; // the step of FUN_0033bdf8's camera, up to 14
    /* 0x3F29 */ char unk_3F29[0x633];
    /* 0x455C */ u8 vtxIndex[BIGSLIME_NUM_VTX]; // MM3D's: which model vertex each of mm's vertices is
    /* 0x45FE */ char unk_45FE[0x2];
    /* 0x4600 */ Vec3f staticVtx[BIGSLIME_NUM_VTX];
    /* 0x4D98 */ Vec3f* dynamicVtx[2]; // by dynamicVtxState
    /* 0x4DA0 */ Vec3f* unk_4DA0[2];   // a second copy of each; every function that moves a vertex writes both
    /* 0x4DA8 */ Vec3f* targetVtx[2];  // mm's sBigslimeTargetVtx, by dynamicVtxState
    /* 0x4DB0 */ Vec3f* unk_4DB0[2];
} EnBigslime;

extern "C" {
void EnBigslime_CheckVtxWallBoundaries(EnBigslime* self); // 0x4ABC38
void FUN_00469940(EnBigslime* self);                      // 0x469940: where mm calls EnBigslime_SetTargetVtxToWideCone
void FUN_0043cee0(EnBigslime* self);                      // 0x43CEE0: where mm calls EnBigslime_SetTargetVtxToThinCone
void FUN_0043d1d8(EnBigslime* self);                  // 0x43D1D8: where mm calls EnBigslime_SetTargetVtxToInverseCone
void FUN_0055c84c(EnBigslime* self, PlayState* play); // 0x55C84C: mm's EnBigslime_SquishFlat
void FUN_00522288(EnBigslime* self, PlayState* play); // 0x522288: mm's EnBigslime_Rise
void EnBigslime_FrozenGround(EnBigslime* self, PlayState* play);        // 0x2C3FDC
void FUN_0040d554(EnBigslime* self, PlayState* play);                   // 0x40D554, mm's EnBigslime_BreakIntoMinislime
void EnBigslime_FrozenFall(EnBigslime* self, PlayState* play);          // 0x2C38D0
void FUN_0037ca7c(EnBigslime* self);                                    // 0x37CA7C, mm's EnBigslime_SetupJumpGekko
void EnBigslime_ThrowMinislime(EnBigslime* self, PlayState* play);      // 0x3BCA4C
void EnBigslime_CutsceneStartBattle(EnBigslime* self, PlayState* play); // 0x280678
void FUN_00280734(EnBigslime* self, PlayState* play);           // 0x280734, mm's EnBigslime_CutsceneNoticePlayer
void FUN_003808c8(EnBigslime* self, PlayState* play);           // 0x3808C8, mm's EnBigslime_SetDynamicVtxThrowPlayer
void FUN_0033bdf8(EnBigslime* self, PlayState* play);           // 0x33BDF8: the intro cutscene's camera
void FUN_004ae710(EnBigslime* self);                            // 0x4AE710, mm's EnBigslime_SetupCutscene
void EnBigslime_DamageGekko(EnBigslime* self, PlayState* play); // 0x2798D8
void EnBigslime_UpdateEffects(EnBigslime* self);                // 0x43CB90
void EnBigslime_UpdateCameraGrabPlayer(EnBigslime* self, PlayState* play); // 0x4CFBF4
// 0x43CD5C, mm's EnBigslime_SetSysMatrix; alpha is not read
void FUN_0043cd5c(Vec3f* pos, PlayState* play, Model* shadowModel, f32 scaleX, f32 scaleZ, f32 scaleY, s16 rotation,
                  f32 alpha);
}

static inline void EnBigslime_GekkoSfxOutsideBigslime(EnBigslime* self, u32 sfxId) {
    Audio_PlaySfx_AtPos(&self->gekkoProjectedPos, sfxId);
}

#endif
