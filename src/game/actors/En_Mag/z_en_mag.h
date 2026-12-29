// The title screen's logo actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mag/z_en_mag.h; MM3D's fields are not mm's, and only those read here are named.
#ifndef MM3D_Z_EN_MAG_H
#define MM3D_Z_EN_MAG_H

#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063badc.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnMag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x24];
    /* 0x21C */ void* model; // FUN_001fd6f4 makes it
    /* 0x220 */ AnimPlayer* unk_220;
    /* 0x224 */ char unk_224[0x4];
    /* 0x228 */ AnimPlayer* unk_228;
    /* 0x22C */ char unk_22C[0x4];
    /* 0x230 */ Unk639D78* request;
    /* 0x234 */ Unk63BADC* texture;
    /* 0x238 */ char unk_238[0x64];
} EnMag; // size = 0x29C

void EnMag_Destroy(Actor* thisx, PlayState* play); // 0x324650

#ifdef __cplusplus
}
#endif

#endif
