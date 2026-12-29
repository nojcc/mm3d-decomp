// Ikana Castle’s pushable block. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Ikana_Block/z_bg_ikana_block.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_IKANA_BLOCK_H
#define MM3D_Z_BG_IKANA_BLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIkanaBlock;

typedef void (*BgIkanaBlockActionFunc)(struct BgIkanaBlock*, PlayState*);

typedef struct BgIkanaBlock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ void* model; // MM3D's: the block's model (FUN_004c7d90)
    /* 0x210 */ BgIkanaBlockActionFunc actionFunc;
    /* 0x214 */ f32* unk_214;  // mm's unk_164
    /* 0x218 */ f32 unk_218;   // mm's unk_168
    /* 0x21C */ f32 unk_21C;   // mm's unk_16C
    /* 0x220 */ f32 unk_220;   // mm's unk_170
    /* 0x224 */ Vec3s unk_224; // mm's unk_174
    /* 0x22A */ char unk_22A[0x1];
    /* 0x22B */ s8 unk_22B; // mm's unk_17B
    /* 0x22C */ u8 unk_22C; // mm's unk_17C
    /* 0x22D */ s8 unk_22D; // mm's unk_17D
    /* 0x22E */ u8 unk_22E; // mm's unk_17E
    /* 0x22F */ s8 unk_22F; // mm's unk_17F
} BgIkanaBlock;

void FUN_004c7d90(Actor* thisx, PlayState* play);        // 0x4C7D90
void func_80B7F034(BgIkanaBlock* self, PlayState* play); // 0x3BF064
void func_80B7F0D0(BgIkanaBlock* self, PlayState* play); // 0x582B50
void func_80B7ED54(BgIkanaBlock* self);                  // 0x4C2FF8
void BgIkanaBlock_Update(Actor* thisx, PlayState* play); // 0x4C7DB8
void func_80B7F0A4(BgIkanaBlock* self);                  // 0x3119C0
void func_80B7F290(BgIkanaBlock* self, PlayState* play); // 0x58091C
void func_80B7F398(BgIkanaBlock* self, PlayState* play); // 0x579320
s32 func_80B7EB94(BgIkanaBlock* self, PlayState* play);  // 0x4FED54

static inline s32 func_80B7EDC4(BgIkanaBlock* self, PlayState* play) {
    Vec3f pos;
    s32 bgId;

    CopyF32(&pos.x, &self->dyna.actor.world.pos.x);
    pos.y = self->dyna.actor.world.pos.y + self->unk_220 + 40.0f;
    CopyF32(&pos.z, &self->dyna.actor.world.pos.z);

    self->dyna.actor.floorHeight =
        BgCheck_EntityRaycastFloor5_2(play, &play->colCtx, &self->dyna.actor.floorPoly, &bgId, &self->dyna.actor, &pos);
    self->dyna.actor.floorBgId = bgId;

    return ((self->dyna.actor.world.pos.y + self->unk_220) - self->dyna.actor.floorHeight) < 2.0f;
}

#ifdef __cplusplus
}
#endif

#endif
