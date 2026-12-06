// Lights (z_lights): from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64light.h, as far as it is used.
#ifndef MM3D_Z3DLIGHT_H
#define MM3D_Z3DLIGHT_H

#include "types.h"

struct LightInfo;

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
    /* 0x0 */ LightNode* listHead;
} LightContext;

#endif
