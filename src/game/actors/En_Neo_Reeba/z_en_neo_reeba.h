// The Leevers of Termina Field's sand. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Neo_Reeba/z_en_neo_reeba.h, as far as it is used.
#ifndef MM3D_Z_EN_NEO_REEBA_H
#define MM3D_Z_EN_NEO_REEBA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnNeoReeba;

typedef void (*EnNeoReebaActionFunc)(struct EnNeoReeba*, PlayState*);

typedef struct EnNeoReeba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x3A0];
    /* 0x620 */ EnNeoReebaActionFunc actionFunc;
    /* 0x624 */ char unk_624[0x48];
    /* 0x66C */ f32 sinkRiseRate;
} EnNeoReeba;

void EnNeoReeba_SetupWaitUnderground(EnNeoReeba* self);  // 0x4DA88C
void EnNeoReeba_Sink(EnNeoReeba* self, PlayState* play); // 0x363724
// Where mm calls EnNeoReeba_SetupChooseAction; its code is also EnWallmas_SetupReturnToCeiling's shape.
void FUN_00480414(EnNeoReeba* self);                           // 0x480414
void EnNeoReeba_ReturnHome(EnNeoReeba* self, PlayState* play); // 0x42E744

#ifdef __cplusplus
}
#endif

#endif
