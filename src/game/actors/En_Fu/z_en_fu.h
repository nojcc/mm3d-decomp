// Honey & Darling. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fu/z_en_fu.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FU_H
#define MM3D_Z_EN_FU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFu;

typedef void (*EnFuActionFunc)(struct EnFu*, PlayState*);

typedef struct EnFu {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x10C];
    /* 0x0304 */ EnFuActionFunc actionFunc;
    /* 0x0308 */ char unk_0308[0xD58];
    /* 0x1060 */ s16 unk_53C; // mm's offset
    /* 0x1062 */ char unk_1062[0x4];
    /* 0x1066 */ s16 unk_542; // mm's offset
    /* 0x1068 */ char unk_1068[0x2];
    /* 0x106A */ s16 unk_546; // mm's offset
    /* 0x106C */ s16 unk_548; // mm's offset
    /* 0x106E */ s16 unk_54A; // mm's offset
    /* 0x1070 */ char unk_1070[0x6];
    /* 0x1076 */ u16 unk_552; // mm's offset
} EnFu;

// The spinning platform the Honey & Darling game runs on (mm's ovl_Bg_Fu_Kaiten), as far as EnFu reads it.
typedef struct BgFuKaiten {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0x4];
    /* 0x210 */ f32 elevation;
    /* 0x214 */ f32 bounceHeight;
    /* 0x218 */ s16 rotationSpeed;
    /* 0x21A */ s16 bounceSpeed;
    /* 0x21C */ s16 bounce;
} BgFuKaiten;

#define CAM_SET_HONEY_AND_DARLING_2 75

void func_8096326C(EnFu* self, PlayState* play); // 0x399154
void func_80963350(EnFu* self, PlayState* play); // 0x2DDCE0
void func_809616E0(EnFu* self, PlayState* play); // 0x45843C
void func_809628BC(EnFu* self);                  // 0x3CE864
void func_80962F4C(EnFu* self, PlayState* play); // 0x242F64
void func_80962BCC(EnFu* self, PlayState* play); // 0x425D84
void func_80962D60(EnFu* self, PlayState* play); // 0x49CBB0
void func_80963630(EnFu* self, PlayState* play); // 0x3CE664

#ifdef __cplusplus
}
#endif

#endif
