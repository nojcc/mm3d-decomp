// Lights (z_lights): from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64light.h, as far as it is used.
#ifndef MM3D_Z3DLIGHT_H
#define MM3D_Z3DLIGHT_H

#include "types.h"

#define LIGHT_DIRECTIONAL 1

typedef struct LightDirectional {
    /* 0x0 */ s8 x;
    /* 0x1 */ s8 y;
    /* 0x2 */ s8 z;
    /* 0x3 */ u8 color[3];
} LightDirectional; // size = 0x6

// A point light as MM3D's Lights_PointNoGlowSetInfo (0x1E9A04) writes it: the position is floats (mm's s16), and
// a byte at 0x10 takes the function's last argument, which mm does not have.
typedef struct LightPoint {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 color[3];
    /* 0x0F */ char unk_0F[0x1];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ char unk_11[0x1];
    /* 0x12 */ s16 radius;
} LightPoint; // size = 0x14

// MM3D keeps params at 0x4 (Lights_DirectionalSetInfo).
typedef union LightParams {
    LightPoint point;
    LightDirectional dir;
} LightParams;

typedef struct LightInfo {
    /* 0x0 */ u8 type;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ LightParams params;
} LightInfo; // size = 0x18

#ifdef __cplusplus
extern "C" {
#endif
void Lights_PointNoGlowSetInfo(LightInfo* info, f32 x, f32 y, f32 z, u8 r, u8 g, u8 b, s16 radius,
                               u8 unk_10); // 0x1E9A04
// FUN_0032d59c is mm's Lights_PointGlowSetInfo, with Lights_PointNoGlowSetInfo's last argument (8 at En_Poh's calls).
void FUN_0032d59c(LightInfo* info, f32 x, f32 y, f32 z, u8 r, u8 g, u8 b, s16 radius,
                  u8 unk_10); // 0x32D59C
// A third point light setter, with 3 as the light's type.
void FUN_0032d5d0(LightInfo* info, f32 x, f32 y, f32 z, u8 r, u8 g, u8 b, s16 radius,
                  u8 unk_10);                            // 0x32D5D0
void FUN_00215f48(LightInfo* info, f32 x, f32 y, f32 z); // 0x215F48
#ifdef __cplusplus
}
#endif

typedef struct LightNode {
    /* 0x0 */ struct LightInfo* info;
    /* 0x4 */ struct LightNode* prev;
    /* 0x8 */ struct LightNode* next;
} LightNode; // size = 0xC

#define LIGHTS_BUFFER_SIZE 32

typedef struct LightsBuffer {
    /* 0x000 */ s32 numOccupied;
    /* 0x004 */ s32 searchIndex;
    /* 0x008 */ LightNode lights[LIGHTS_BUFFER_SIZE];
} LightsBuffer; // size = 0x188

typedef struct LightContext {
    /* 0x00 */ LightNode* listHead;
    /* 0x04 */ char unk_04[0xC];
    /* 0x10 */ u8 fogColor[3];
    /* 0x13 */ char unk_13[0x1];
    /* 0x14 */ u8 zFar; // a byte in MM3D (LightContext_SetFog stores one); mm's is an s16 after fogNear
    /* 0x15 */ char unk_15[0x1];
    /* 0x16 */ s16 fogNear;
    /* 0x18 */ struct Unk79CEC0* unk_18; // FUN_00160480 makes the three
    /* 0x1C */ struct Unk1F202C* unk_1C;
    /* 0x20 */ void* unk_20;
} LightContext; // size = 0x24

#endif
