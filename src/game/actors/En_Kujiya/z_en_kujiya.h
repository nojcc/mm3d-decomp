// The Lottery Shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kujiya/z_en_kujiya.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KUJIYA_H
#define MM3D_Z_EN_KUJIYA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnKujiya;

typedef void (*EnKujiyaActionFunc)(struct EnKujiya*, PlayState*);

typedef struct EnKujiya {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnKujiyaActionFunc actionFunc;
    /* 0x1FC */ s16 timer;
    /* 0x1FE */ u16 textId;
} EnKujiya;

void EnKujiya_SetupWait(EnKujiya* self);                   // 0x4CB20C
void FUN_0042c36c(EnKujiya* self, PlayState* play);        // 0x42C36C, mm's EnKujiya_Wait
void FUN_0039d464(EnKujiya* self, PlayState* play);        // 0x39D464, mm's EnKujiya_Talk
void EnKujiya_TurnToOpen(EnKujiya* self, PlayState* play); // 0x2E3200

#ifdef __cplusplus
}
#endif

#endif
