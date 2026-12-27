// The Deku Princess. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dnp/z_en_dnp.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNP_H
#define MM3D_Z_EN_DNP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*EnDnpActionFunc)(struct EnDnp*, struct PlayState*);

typedef struct EnDnp {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ EnDnpActionFunc actionFunc;
    /* 0x288 */ char unk_288[0xC84];
    /* 0xF0C */ u16 unk_F0C; // mm's unk_322
    /* 0xF0E */ char unk_F0E[0x2];
    /* 0xF10 */ s32 msgScriptPos;
    /* 0xF14 */ char unk_F14[0x2];
    /* 0xF16 */ s16 unk_F16; // mm's unk_32E
} EnDnp;

void func_80B3D558(EnDnp* self, PlayState* play); // 0x52C2E0
void func_80B3D2D4(EnDnp* self, PlayState* play); // 0x52C3AC

#ifdef __cplusplus
}
#endif

#endif
