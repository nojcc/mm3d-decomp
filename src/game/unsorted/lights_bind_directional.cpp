/* armcc 5.04 b82 matched TU. */
/* FUN_004648ac (0x4648AC): mm's Lights_BindDirectional: takes the next of ten lights for a directional light that is
 * not black, and copies its colors and direction. Written from the game's code. */
#include "global.h"

typedef struct Unk4648ACLight {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 color[3];
    /* 0x04 */ u8 colorCopy[3];
    /* 0x07 */ char unk_07[0x3];
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s8 dir[3];
    /* 0x0F */ char unk_0F[0x9];
} Unk4648ACLight; // size = 0x18

typedef struct Lights {
    /* 0x00 */ u16 dirCount;
    /* 0x02 */ u16 count;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ Unk4648ACLight lights[10];
} Lights;

static inline Unk4648ACLight* Lights_FindSlot(Lights* lights) {
    if (lights->count >= 10) {
        return NULL;
    }
    return &lights->lights[lights->count++];
}

extern "C" {

void FUN_004648ac(Lights* lights, LightParams* params, void* unused) {
    Unk4648ACLight* light;

    if (params->dir.color[0] + params->dir.color[1] + params->dir.color[2] > 0) {
        light = Lights_FindSlot(lights);
        if (light != NULL) {
            light->type = 0;
            light->unk_0A = 0xFFFF;
            light->color[0] = light->colorCopy[0] = params->dir.color[0];
            light->color[1] = light->colorCopy[1] = params->dir.color[1];
            light->color[2] = light->colorCopy[2] = params->dir.color[2];
            light->dir[0] = params->dir.x;
            light->dir[1] = params->dir.y;
            light->dir[2] = params->dir.z;
            lights->dirCount++;
        }
    }
}
}
