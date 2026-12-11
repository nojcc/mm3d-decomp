// Beaver Bros., the younger brother. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Az/z_en_az.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AZ_H
#define MM3D_Z_EN_AZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAz;

typedef void (*EnAzActionFunc)(struct EnAz*, PlayState*);

typedef struct EnAz {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnAzActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x9EC];
    /* 0xBE8 */ u16 unk_374; // mm's name
    /* 0xBEA */ char unk_BEA[0x5A];
    /* 0xC44 */ s16 csId; // mm's csIdList[0]
} EnAz;

void EnAz_Draw(Actor* thisx, PlayState* play);   // 0x3528FC
void func_80A97C4C(EnAz* self, PlayState* play); // 0x5676D0
void func_80A95CEC(EnAz* self, PlayState* play); // 0x557F18

#ifdef __cplusplus
}
#endif

#endif
