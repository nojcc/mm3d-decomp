// The fence Epona jumps. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Umajump/z_bg_umajump.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_UMAJUMP_H
#define MM3D_Z_BG_UMAJUMP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgUmajump;

typedef void (*BgUmajumpActionFunc)(struct BgUmajump*, PlayState*);

typedef struct BgUmajump {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x208 */ char unk_208[0x4];
    /* 0x20C */ BgUmajumpActionFunc actionFunc;
    /* 0x210 */ char unk_210[0x4];
    /* 0x214 */ s32 hasSoundPlayed;
    /* 0x218 */ Actor* horse;
} BgUmajump;

void BgUmajump_PlayCutscene(BgUmajump* self, PlayState* play); // 0x370A98

#ifdef __cplusplus
}
#endif

#endif
