// The warp pad tag that respawns the player (the Moon's and Sakon's Hideout). From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_En_Warp_Tag/z_en_warp_tag.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_WARP_TAG_H
#define MM3D_Z_EN_WARP_TAG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnWarptag;

typedef void (*EnWarptagActionFunc)(struct EnWarptag*, PlayState*);

typedef struct EnWarptag {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ s8 dangeonKeepObjectSlot;
    /* 0x20D */ char unk_20D[0x1];
    /* 0x20E */ union {
        s16 unkValue15E; // mm's union at its 0x15E
        s16 grottoExitDelay;
    };
    /* 0x210 */ EnWarptagActionFunc actionFunc;
    /* 0x214 */ void* model; // func_003B9C2C's
} EnWarptag;

#define NA_SE_PL_WARP_PLATE 0x10001A8 // MM3D's id

#define WARPTAG_GET_3C0_MAX(thisx) ((thisx)->params & 0x3C0)
#define WARPTAG_GET_3C0(thisx) (((thisx)->params >> 6) & 0xF)
#define WARPTAG_GET_EXIT_INDEX(thisx) ((thisx)->params & 0x3F)
#define WARPTAG_GET_INVISIBLE(thisx) ((thisx)->params < 0) // 0x8000 flag
#define WARPTAG_3C0_MAX 0x3C0

extern InitChainEntry sEnWarptagInitChain[]; // 0x00686E48, mm's sInitChain

void EnWarptag_Init(Actor* thisx, PlayState* play);                      // 0x433310
void EnWarpTag_CheckDungeonKeepObject(EnWarptag* self, PlayState* play); // 0x2CDD5C
void EnWarpTag_Draw(Actor* thisx, PlayState* play);                      // 0x483438
void EnWarpTag_WaitForPlayer(EnWarptag* self, PlayState* play);          // 0x37E3F8
void EnWarpTag_Unused809C09A0(EnWarptag* self, PlayState* play);         // 0x56BA00
void EnWarpTag_Unused809C0A20(EnWarptag* self, PlayState* play);         // 0x3BCCE0
void EnWarpTag_RespawnPlayer(EnWarptag* self, PlayState* play);          // 0x574FD4
void EnWarpTag_GrottoReturn(EnWarptag* self, PlayState* play);           // 0x2AA200

#ifdef __cplusplus
}
#endif

#endif
