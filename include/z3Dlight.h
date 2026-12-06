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

// MM3D keeps params at 0x4 (Lights_DirectionalSetInfo); mm's union also holds a point light, not used here.
typedef union LightParams {
    LightDirectional dir;
} LightParams;

typedef struct LightInfo {
    /* 0x0 */ u8 type;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ LightParams params;
} LightInfo;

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
} LightContext;

#endif
