// The warp pad tag that respawns the player (the Moon's and Sakon's Hideout). From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Warp_Tag/z_en_warp_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WARP_TAG_H
#define MM3D_Z_EN_WARP_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWarptag;

typedef struct EnWarptag {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x2];
    /* 0x20E */ union {
        s16 unkValue15E; // mm's union at its 0x15E
        s16 grottoExitDelay;
    };
} EnWarptag;

#define NA_SE_PL_WARP_PLATE 0x10001A8 // MM3D's id

#define WARPTAG_GET_EXIT_INDEX(thisx) ((thisx)->params & 0x3F)

void EnWarpTag_RespawnPlayer(EnWarptag* self, PlayState* play); // 0x574FD4

#ifdef __cplusplus
}
#endif

#endif
