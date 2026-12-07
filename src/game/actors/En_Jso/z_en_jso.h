// The Garo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Jso/z_en_jso.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_JSO_H
#define MM3D_Z_EN_JSO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJso;

typedef void (*EnJsoActionFunc)(struct EnJso*, PlayState*);

typedef struct EnJso {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x1384];
    /* 0x157C */ EnJsoActionFunc actionFunc;
    /* 0x1580 */ s16 action;
    /* 0x1582 */ char unk_1582[0x4];
    /* 0x1586 */ s16 attackMovementTimer;
    /* 0x1588 */ char unk_1588[0xD8];
    /* 0x1660 */ ColliderCylinder bodyCollider;
} EnJso;

#define EN_JSO_ACTION_DASH_ATTACK 5

#define NA_SE_EN_ANSATSUSYA_ENTRY 0x100047A  // SFX_FLAG folded in
#define NA_SE_EN_ANSATSUSYA_DASH_2 0x1000626 // SFX_FLAG folded in

void EnJso_DashAttack(EnJso* self, PlayState* play);       // 0x557520
void EnJso_SpinBeforeAttack(EnJso* self, PlayState* play); // 0x2A6F88

#ifdef __cplusplus
}
#endif

#endif
