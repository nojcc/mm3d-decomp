// A giant rupee. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sc_Ruppe/z_en_sc_ruppe.h, as far as func_80BD6A8C reads it.
// MM3D's collider follows the actor, and the display time follows the action.
#ifndef MM3D_Z_EN_SC_RUPPE_H
#define MM3D_Z_EN_SC_RUPPE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnScRuppe;

typedef void (*EnScRuppeActionFunc)(struct EnScRuppe*, PlayState*);

typedef struct EnScRuppe {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnScRuppeActionFunc actionFunc;
    /* 0x254 */ s16 ruppeDisplayTime;
    /* 0x256 */ s16 ruppeIndex;
    /* 0x258 */ void* model; // MM3D's
} EnScRuppe;

// mm's sRupeeInfo entries are a texture and an amount. MM3D's table is the amounts alone.
extern s16 sRupeeInfo[]; // 0x00682C9C

void func_80BD6A8C(EnScRuppe* self, PlayState* play); // 0x40C5EC
void func_80BD6B18(EnScRuppe* self, PlayState* play); // 0x3DC94C
void FUN_00431b70(Actor* thisx, PlayState* play);     // 0x431B70, mm's EnScRuppe_Destroy

#ifdef __cplusplus
}
#endif

#endif
