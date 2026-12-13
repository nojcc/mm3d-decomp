// A soldier who blocks a door. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Stop_heishi/z_en_stop_heishi.h, as far as EnStopheishi_UpdateHeadNormal reads it.
#ifndef MM3D_Z_EN_STOP_HEISHI_H
#define MM3D_Z_EN_STOP_HEISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnStopheishi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x71A];
    /* 0x912 */ s16 pitchToPlayer;
    /* 0x914 */ s16 headRotXTarget;
} EnStopheishi;

void EnStopheishi_UpdateHeadNormal(EnStopheishi* self, PlayState* play); // 0x48FD50

#ifdef __cplusplus
}
#endif

#endif
