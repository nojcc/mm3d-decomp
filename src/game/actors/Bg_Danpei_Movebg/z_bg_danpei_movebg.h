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
#define DANPEI_MOVEBG_FLAG_2 (1 << 1)
#define DANPEI_MOVEBG_FLAG_4 (1 << 2)
#define DANPEI_MOVEBG_FLAG_8 (1 << 3)
#define DANPEI_MOVEBG_FLAG_10 (1 << 4)

typedef struct BgDanpeiMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgDanpeiMovebgActionFunc actionFunc;
    /* 0x210 */ ActorPathing actorPath;
    /* 0x27C */ u16 flags;
    /* 0x27E */ u16 prevFlags;
} BgDanpeiMovebg;

void func_80AF70FC(BgDanpeiMovebg* self, PlayState* play); // 0x300C80
void func_80AF71FC(BgDanpeiMovebg* self, PlayState* play); // 0x338B84
void func_80AF72F8(BgDanpeiMovebg* self, PlayState* play); // 0x338DD8
void func_80AF7354(BgDanpeiMovebg* self, PlayState* play); // 0x338CA8
void func_80AF746C(BgDanpeiMovebg* self, PlayState* play); // 0x338E60

#ifdef __cplusplus
}
#endif

#endif
