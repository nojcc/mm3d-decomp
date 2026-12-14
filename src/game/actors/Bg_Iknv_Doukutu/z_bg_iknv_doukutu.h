// Sakon's hideout. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Iknv_Doukutu/z_bg_iknv_doukutu.h, as far as BgIknvDoukutu_FadeInWater reads it.
#ifndef MM3D_Z_BG_IKNV_DOUKUTU_H
#define MM3D_Z_BG_IKNV_DOUKUTU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgIknvDoukutu;

typedef void (*BgIknvDoukutuActionFunc)(struct BgIknvDoukutu*, PlayState*);

typedef struct BgIknvDoukutu {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ s16 unk_20C;
    /* 0x20E */ u16 cueType;
    /* 0x210 */ f32 opacity;
    /* 0x214 */ BgIknvDoukutuActionFunc actionFunc;
} BgIknvDoukutu;

void BgIknvDoukutu_FadeInWater(BgIknvDoukutu* self, PlayState* play); // 0x3BF4AC
void BgIknvDoukutu_Dry(BgIknvDoukutu* self, PlayState* play);         // 0x25AFA8
void BgIknvDoukutu_FillSpring(BgIknvDoukutu* self, PlayState* play);  // 0x383160
void BgIknvDoukutu_DoNothing(BgIknvDoukutu* self, PlayState* play);   // 0x43F7C0

#ifdef __cplusplus
}
#endif

#endif
