// A soldier who blocks a door. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Stop_heishi/z_en_stop_heishi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_STOP_HEISHI_H
#define MM3D_Z_EN_STOP_HEISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnStopheishi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x68E];
    /* 0x912 */ s16 pitchToPlayer;
    /* 0x914 */ s16 headRotXTarget;
    /* 0x916 */ char unk_916[0x3A];
    /* 0x950 */ ColliderCylinder collider;
} EnStopheishi;

void EnStopheishi_UpdateHeadNormal(EnStopheishi* self, PlayState* play); // 0x48FD50
void FUN_004a5320(Actor* thisx, PlayState* play);                        // 0x4A5320, mm's EnStopheishi_Destroy

#ifdef __cplusplus
}
#endif

#endif
