// The Mad Scrub. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DEKUNUTS_H
#define MM3D_Z_EN_DEKUNUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDekunuts;

typedef void (*EnDekunutsActionFunc)(struct EnDekunuts*, PlayState*);

typedef struct EnDekunuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x418];
    /* 0x698 */ EnDekunutsActionFunc actionFunc;
    /* 0x69C */ char unk_69C[0x4];
    /* 0x6A0 */ s16 unk_190; // mm's name, after its offset there
} EnDekunuts;

#define DEKU_SCRUB_ANIM_BURROW ((struct AnimationHeader*)2) // mm's gDekuScrubBurrowAnim, an index

void func_808BDD54(EnDekunuts* self, PlayState* play); // 0x2FCB90

#ifdef __cplusplus
}
#endif

#endif
