// The Song of Soaring's warp and arrival effects (wings, wind capsule, feathers). From zeldaret/mm (CC0-1.0),
// commit c632c7afa7c1, src/overlays/actors/ovl_En_Test7/z_en_test7.h, as far as the functions in this directory
// read it.
#ifndef MM3D_Z_EN_TEST7_H
#define MM3D_Z_EN_TEST7_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTest7;

typedef void (*EnTest7PlayerCamFunc)(struct EnTest7*, PlayState*);
typedef void (*EnTest7ActionFunc)(struct EnTest7*, PlayState*);

#define OWL_WARP_CS_GET_OCARINA_MODE(thisx) ((thisx)->params)

typedef struct OwlWarpWindCapsule {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 xzScale;
    /* 0x0C */ f32 yScale;
    /* 0x10 */ s16 yaw;
} OwlWarpWindCapsule; // size = 0x14

typedef enum OwlWarpFeatherType {
    /* 0 */ OWL_WARP_FEATHER_TYPE_DISABLED,
    /* 1 */ OWL_WARP_FEATHER_TYPE_1,
    /* 2 */ OWL_WARP_FEATHER_TYPE_2
} OwlWarpFeatherType;

typedef struct OwlWarpFeather {
    /* 0x00 */ s32 type; // OwlWarpFeatherType
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ Vec3f velocity;
    /* 0x20 */ Vec3f accel;
    /* 0x2C */ f32 scale;
    /* 0x30 */ Vec3s rot;
    /* 0x36 */ Vec3s angularVelocity;
} OwlWarpFeather; // size = 0x3C

#define OWL_WARP_NUM_FEATHERS 100

#define OWL_WARP_FLAGS_DRAW_WINGS (1 << 0)
#define OWL_WARP_FLAGS_DRAW_WIND_CAPSULE (1 << 1)
#define OWL_WARP_FLAGS_DRAW_LENS_FLARE (1 << 2)
#define OWL_WARP_FLAGS_8 (1 << 3)
#define OWL_WARP_FLAGS_10 (1 << 4)
#define OWL_WARP_FLAGS_20 (1 << 5)
#define OWL_WARP_FLAGS_40 (1 << 6)
#define OWL_WARP_FLAGS_80 (1 << 7)

typedef struct EnTest7 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ s32 flags;
    /* 0x01FC */ char unk_01FC[0x194];
    /* 0x0390 */ OwlWarpWindCapsule windCapsule;
    /* 0x03A4 */ OwlWarpFeather feathers[OWL_WARP_NUM_FEATHERS];
    /* 0x1B14 */ char unk_1B14[0x1410];
    /* 0x2F24 */ s32 timer;
    /* 0x2F28 */ EnTest7ActionFunc actionFunc;
    /* 0x2F2C */ EnTest7PlayerCamFunc playerCamFunc;
    /* 0x2F30 */ Vec3f subCamEye;
    /* 0x2F3C */ Vec3f subCamAt;
    /* 0x2F48 */ f32 subCamFov;
    /* 0x2F4C */ char unk_2F4C[0x28];
    /* 0x2F74 */ ActorFunc playerDrawFunc;
} EnTest7;

void EnTest7_AddFeather(OwlWarpFeather* feather, Vec3f* pos, s32 isPosYRand);                            // 0x3E1A24
void EnTest7_AddAndChooseFeather(PlayState* play, OwlWarpFeather* feathers, Vec3f* pos, s32 isPosYRand); // 0x3E1C48
void EnTest7_WarpCsPart6(EnTest7* self, PlayState* play);                                                // 0x287498
void EnTest7_ArriveCsPart2(EnTest7* self, PlayState* play);                                              // 0x34334C
void EnTest7_WarpCsWarp(EnTest7* self, PlayState* play);                                                 // 0x313DC0

#ifdef __cplusplus
}
#endif

#endif
