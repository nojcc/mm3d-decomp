// A Gossip Stone. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gs/z_en_gs.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GS_H
#define MM3D_Z_EN_GS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGs;

typedef void (*EnGsActionFunc)(struct EnGs*, PlayState*);

typedef struct EnGs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ EnGsActionFunc actionFunc;
    /* 0x254 */ char unk_254[0x6];
    /* 0x25A */ s16 unk_25A; // mm's unk_19A
    /* 0x25C */ char unk_25C[0x14];
    /* 0x270 */ Vec3f unk_270[2]; // mm's unk_1B0
    /* 0x288 */ char unk_288[0xC];
    /* 0x294 */ s16 unk_294; // mm's unk_1D4
    /* 0x296 */ char unk_296[0x36];
    /* 0x2CC */ s32 getItemId;
} EnGs;

void func_80997D38(EnGs* self, PlayState* play); // 0x56B53C
void func_809989F4(EnGs* self, PlayState* play); // 0x24D6BC
void func_8099807C(EnGs* self, PlayState* play); // 0x2A786C

#ifdef __cplusplus
}
#endif

#endif
