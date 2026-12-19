// The Happy Mask Salesman. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Osn/z_en_osn.h, as far as EnOsn_Update reads it.
// MM3D's collider follows the actor, and the skeleton follows the collider.
#ifndef MM3D_Z_EN_OSN_H
#define MM3D_Z_EN_OSN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnOsn;

typedef void (*EnOsnActionFunc)(struct EnOsn*, PlayState*);

#define ENOSN_GET_TYPE(thisx) ((thisx)->params & 3)

#define OSN_TYPE_CHOOSE 0

typedef struct EnOsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2DC */ char unk_2DC[0x1F0];
    /* 0x4CC */ EnOsnActionFunc actionFunc;
    /* 0x4D0 */ Vec3s headRot;
    /* 0x4D6 */ Vec3s torsoRot;
} EnOsn;

void EnOsn_Update(Actor* thisx, PlayState* play); // 0x3A2224
void EnOsn_Draw(Actor* thisx, PlayState* play);   // 0x3A1F48

#ifdef __cplusplus
}
#endif

#endif
