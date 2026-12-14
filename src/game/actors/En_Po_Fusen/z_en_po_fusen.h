// The Poe balloon Romani shoots at the ranch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Po_Fusen/z_en_po_fusen.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_PO_FUSEN_H
#define MM3D_Z_EN_PO_FUSEN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPoFusen;

typedef void (*EnPoFusenActionFunc)(struct EnPoFusen*, PlayState*);

#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_POP 2

typedef struct EnPoFusen {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x90];
    /* 0x288 */ EnPoFusenActionFunc actionFunc;
    /* 0x28C */ char unk_28C[0x424];
    /* 0x6B0 */ s16 fuse;
} EnPoFusen;

void EnPoFusen_Pop(EnPoFusen* self, PlayState* play);      // 0x36473C
void EnPoFusen_Idle(EnPoFusen* self, PlayState* play);     // 0x3647C4
void EnPoFusen_IdleFuse(EnPoFusen* self, PlayState* play); // 0x45CDC4

#ifdef __cplusplus
}
#endif

#endif
