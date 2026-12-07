// An Octorok of the Town Shooting Gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Okuta/z_en_syateki_okuta.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SYATEKI_OKUTA_H
#define MM3D_Z_EN_SYATEKI_OKUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSyatekiOkuta;

typedef void (*EnSyatekiOkutaActionFunc)(struct EnSyatekiOkuta*, PlayState*);

typedef struct EnSyatekiOkuta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ EnSyatekiOkutaActionFunc actionFunc;
} EnSyatekiOkuta;

#define SG_OCTO_ANIM_APPEAR ((struct AnimationHeader*)5) // mm's gOctorokAppearAnim, an index

void EnSyatekiOkuta_DoNothing(EnSyatekiOkuta* self, PlayState* play); // 0x3EEDB0

#ifdef __cplusplus
}
#endif

#endif
