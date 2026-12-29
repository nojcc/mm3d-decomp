// Mikau's grave and the song pedestals. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sekihi/z_en_sekihi.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SEKIHI_H
#define MM3D_Z_EN_SEKIHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSekihi;

typedef void (*EnSekihiActionFunc)(struct EnSekihi*, PlayState*);

typedef struct EnSekihi {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x8];
    /* 0x214 */ void* models[2]; // freed by the destroy function
    /* 0x21C */ s8 objectSlot;
    /* 0x21D */ char unk_21D[0x3];
    /* 0x220 */ EnSekihiActionFunc actionFunc;
} EnSekihi; // size = 0x224

void FUN_00431bd4(Actor* thisx, PlayState* play);   // 0x431BD4, mm's EnSekihi_Update
void FUN_00311c68(Actor* thisx, PlayState* play);   // 0x311C68
void FUN_0058635c(EnSekihi* self, PlayState* play); // 0x58635C: FUN_00311c68's next action

#ifdef __cplusplus
}
#endif

#endif
