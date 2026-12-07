// The Swordsman's School's teacher. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kendo_Js/z_en_kendo_js.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KENDO_JS_H
#define MM3D_Z_EN_KENDO_JS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WEEKEVENTREG_RECEIVED_SWORDSMANS_SCHOOL_HEART_PIECE PACK_WEEKEVENTREG_FLAG(63, 0x20)

typedef struct EnKendoJs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x574];
    /* 0x76C */ s16 curTextId;
} EnKendoJs;

void EnKendoJs_SetupMessageStateHandler(EnKendoJs* self, PlayState* play); // 0x4B9468

#ifdef __cplusplus
}
#endif

#endif
