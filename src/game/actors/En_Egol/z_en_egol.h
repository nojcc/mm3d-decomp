// The Eyegore. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Egol/z_en_egol.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_EGOL_H
#define MM3D_Z_EN_EGOL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEgol;

typedef void (*EnEgolActionFunc)(struct EnEgol*, PlayState*);

typedef struct EnEgol {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xA28];
    /* 0xC20 */ Path* path;
    /* 0xC24 */ s16 waypoint;
    /* 0xC26 */ char unk_C26[0xA0];
    /* 0xCC6 */ s16 pathIndex;
    /* 0xCC8 */ char unk_CC8[0xB4];
    /* 0xD7C */ Vec3f waypointPos;
} EnEgol; // size = 0xD88 (at least); mm's offsets + 0x974

void EnEgol_FootstepEffects(EnEgol* self, PlayState* play, f32 leftFootFrame, f32 rightFootFrame); // 0x248B3C
void EnEgol_SetupStop(EnEgol* self);                                                               // 0x30AC58

#ifdef __cplusplus
}
#endif

#endif
