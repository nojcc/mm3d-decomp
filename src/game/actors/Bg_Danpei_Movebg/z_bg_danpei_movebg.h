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

#define BGDANPEIMOVEBG_GET_PATH_INDEX(thisx) ((thisx)->params & 0x7F)
#define BGDANPEIMOVEBG_GET_TYPE(thisx) (((thisx)->params >> 0xE) & 3)
#define NA_SE_EV_PLATE_LIFT_LEVEL 0x1000359 // SFX_FLAG folded in

typedef struct BgDanpeiMovebg {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgDanpeiMovebgActionFunc actionFunc;
    /* 0x210 */ ActorPathing actorPath;
    /* 0x27C */ u16 flags;
    /* 0x27E */ u16 prevFlags;
    /* 0x280 */ void* model; // MM3D's: FUN_001f4fec's
    /* 0x284 */ s8 objectSlot;
} BgDanpeiMovebg;

extern u16 D_80AF7530[];            // 0x0065C7B4
extern s32 D_0065C7B8[];            // mm's D_80AF7534, by model index
extern s32 D_0065C7BC[];            // mm's D_80AF7538, by collision index
extern InitChainEntry D_0065C7C0[]; // mm's sInitChain

void FUN_004e0c0c(Actor* thisx, PlayState* play); // 0x4E0C0C: draws the model

void BgDanpeiMovebg_Init(Actor* thisx, PlayState* play);   // 0x4C76FC
void func_80AF6EA8(BgDanpeiMovebg* self, PlayState* play); // 0x443164

void func_80AF70FC(BgDanpeiMovebg* self, PlayState* play);      // 0x300C80
void func_80AF71FC(BgDanpeiMovebg* self, PlayState* play);      // 0x338B84
void func_80AF72F8(BgDanpeiMovebg* self, PlayState* play);      // 0x338DD8
void func_80AF7354(BgDanpeiMovebg* self, PlayState* play);      // 0x338CA8
void func_80AF746C(BgDanpeiMovebg* self, PlayState* play);      // 0x338E60
s32 func_80AF6DE0(PlayState* play, ActorPathing* actorPathing); // 0x4C60D4

static inline u16 func_80AF705C(BgDanpeiMovebg* self, u16 flags) {
    u16 newFlags = flags & ~(DANPEI_MOVEBG_FLAG_4 | DANPEI_MOVEBG_FLAG_8 | DANPEI_MOVEBG_FLAG_10);

    if (FUN_00486ee4(&self->dyna) && (self->flags & DANPEI_MOVEBG_FLAG_1)) {
        newFlags |= DANPEI_MOVEBG_FLAG_4;
    }
    if (FUN_004ec7dc(&self->dyna)) {
        if (gCommonData.save.playerForm == PLAYER_FORM_DEKU) {
            newFlags |= DANPEI_MOVEBG_FLAG_8;
        } else {
            newFlags |= DANPEI_MOVEBG_FLAG_10;
        }
    }
    return newFlags;
}

#ifdef __cplusplus
}
#endif

#endif
