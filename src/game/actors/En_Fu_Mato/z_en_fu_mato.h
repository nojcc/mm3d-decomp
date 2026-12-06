// Honey and Darling’s targets. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fu_Mato/z_en_fu_mato.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FU_MATO_H
#define MM3D_Z_EN_FU_MATO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFuMato;

typedef void (*EnFuMatoActionFunc)(struct EnFuMato*, PlayState*);

typedef struct EnFuMato {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ EnFuMatoActionFunc actionFunc;
} EnFuMato;

// Honey and Darling, the targets' parent; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fu/z_en_fu.h, as far as these functions read it.
typedef struct EnFu {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0xE6E];
    /* 0x1066 */ s16 unk_1066; // mm's unk_542
    /* 0x1068 */ char unk_1068[0x6];
    /* 0x106E */ s16 unk_106E; // mm's unk_54A
} EnFu;

void func_80ACE51C(EnFuMato* self, PlayState* play); // 0x425C64

#ifdef __cplusplus
}
#endif

#endif
