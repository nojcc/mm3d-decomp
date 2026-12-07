// Mamamu Yan, the dog race owner. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Aob_01/z_en_aob_01.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_AOB_01_H
#define MM3D_Z_EN_AOB_01_H

#include "global.h"

#include "game/actors/En_Racedog/z_en_racedog.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAob01;

typedef void (*EnAob01ActionFunc)(struct EnAob01*, PlayState*);

typedef struct EnAob01 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnAob01ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0xB1C];
    /* 0xD18 */ Actor* dogToFollow;
    /* 0xD1C */ char unk_D1C[0x38];
    /* 0xD54 */ s16 csId;
} EnAob01;

void EnAob01_Race_StartCutscene(EnAob01* self, PlayState* play); // 0x4521C4

#ifdef __cplusplus
}
#endif

#endif
