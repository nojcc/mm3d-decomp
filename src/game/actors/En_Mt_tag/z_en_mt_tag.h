// The Goron race manager. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mt_tag/z_en_mt_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MT_TAG_H
#define MM3D_Z_EN_MT_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMttag;

typedef void (*EnMttagActionFunc)(struct EnMttag*, PlayState*);

typedef struct EnMttag {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMttagActionFunc actionFunc;
} EnMttag;

void EnMttag_RaceStart(EnMttag* self, PlayState* play);           // 0x52E8D4
void EnMttag_HandleCantWinChoice(EnMttag* self, PlayState* play); // 0x52E1A8

#ifdef __cplusplus
}
#endif

#endif
