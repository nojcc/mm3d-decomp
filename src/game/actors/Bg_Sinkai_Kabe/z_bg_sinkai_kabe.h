// The wall of the Deep Pythons' den at Pinnacle Rock. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Sinkai_Kabe/z_bg_sinkai_kabe.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_SINKAI_KABE_H
#define MM3D_Z_BG_SINKAI_KABE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/En_Dragon/z_en_dragon.h"
#include "game/actors/En_Ot/z_en_ot.h"

struct BgSinkaiKabe;

typedef void (*BgSinkaiKabeActionFunc)(struct BgSinkaiKabe*, PlayState*);

typedef struct BgSinkaiKabe {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgSinkaiKabeActionFunc actionFunc;
    /* 0x210 */ Actor* deepPython;
    /* 0x214 */ s16 csIdList[2];
    /* 0x218 */ char unk_218[0x4];
    /* 0x21C */ s32 pythonIndex;
} BgSinkaiKabe;

void BgSinkaiKabe_WaitForPlayer(BgSinkaiKabe* self, PlayState* play); // 0x570F98

#ifdef __cplusplus
}
#endif

#endif
