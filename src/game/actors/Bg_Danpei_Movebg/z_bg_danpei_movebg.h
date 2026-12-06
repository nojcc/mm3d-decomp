// Beneath the Graveyard's moving platforms. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_DANPEI_MOVEBG_H
#define MM3D_Z_BG_DANPEI_MOVEBG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgDanpeiMovebg;

typedef void (*BgDanpeiMovebgActionFunc)(struct BgDanpeiMovebg*, PlayState*);

#define DANPEI_MOVEBG_FLAG_1 (1 << 0)

typedef struct BgDanpeiMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgDanpeiMovebgActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x6C];
    /* 0x27C */ u16 flags;
    /* 0x27E */ u16 prevFlags;
} BgDanpeiMovebg;

#ifdef __cplusplus
}
#endif

#endif
