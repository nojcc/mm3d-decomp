// The Snowhead Temple bombable wall. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Hakugin_Bombwall/z_bg_hakugin_bombwall.h, its fields at MM3D's offsets.
#ifndef MM3D_Z_BG_HAKUGIN_BOMBWALL_H
#define MM3D_Z_BG_HAKUGIN_BOMBWALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BGHAKUGIN_BOMBWALL_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define BGHAKUGIN_BOMBWALL_100(thisx) (((thisx)->params >> 8) & 1)

struct BgHakuginBombwall;

typedef void (*BgHakuginBombwallActionFunc)(struct BgHakuginBombwall*, PlayState*);
typedef s32 (*BgHakuginBombwallUnkFunc)(struct BgHakuginBombwall*, PlayState*);
typedef void (*BgHakuginBombwallUnkFunc2)(struct BgHakuginBombwall*, PlayState*);

typedef struct BgHakuginBombwall {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider;
    /* 0x264 */ BgHakuginBombwallActionFunc actionFunc;
    /* 0x268 */ s32 unk_1AC; // mm's name, after its offset there
    /* 0x26C */ void* model; // MM3D's; FUN_001f4fec makes it, the Draw draws it
} BgHakuginBombwall;         // size = 0x270

void BgHakuginBombwall_Init(Actor* thisx, PlayState* play);   // 0x4E81FC
void FUN_004e8320(Actor* thisx, PlayState* play);             // 0x4E8320
void FUN_004f85dc(Actor* thisx, PlayState* play);             // 0x4F85DC: BgHakuginBombwall_Update, one of five copies
void FUN_004f85b4(Actor* thisx, PlayState* play);             // 0x4F85B4
void func_80ABBFC0(BgHakuginBombwall* self, PlayState* play); // 0x4E6684
void func_80ABC2E0(BgHakuginBombwall* self, PlayState* play); // 0x4ECFC0
void func_80ABC58C(BgHakuginBombwall* self, PlayState* play); // 0x4ABD94
void func_80ABC7FC(BgHakuginBombwall* self, PlayState* play); // 0x4C1658
s32 func_80ABCB5C(BgHakuginBombwall* self, PlayState* play);  // 0x4DE6A4
s32 func_80ABCC00(BgHakuginBombwall* self, PlayState* play);  // 0x4E65D4
void func_80ABCCE4(BgHakuginBombwall* self, PlayState* play); // 0x381C90
void func_80ABCD98(BgHakuginBombwall* self, PlayState* play); // 0x46E0DC
void func_80ABCE60(BgHakuginBombwall* self, PlayState* play); // 0x445790

#ifdef __cplusplus
}
#endif

#endif
