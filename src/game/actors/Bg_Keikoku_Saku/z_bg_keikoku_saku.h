// The Termina Field fence that slides open. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Keikoku_Saku/z_bg_keikoku_saku.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_KEIKOKU_SAKU_H
#define MM3D_Z_BG_KEIKOKU_SAKU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgKeikokuSaku;

typedef void (*BgKeikokuSakuActionFunc)(struct BgKeikokuSaku*, PlayState*);

typedef struct BgKeikokuSaku {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgKeikokuSakuActionFunc actionFunc;
    /* 0x210 */ s16 switchFlag;
    /* 0x212 */ s16 timer;
} BgKeikokuSaku;

#ifdef __cplusplus
}
#endif

#endif
