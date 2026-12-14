// The Garo spawner. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Encount3/z_en_encount3.h, as far as it is used. Its fields are mm's, 0xB4 bytes later.
#ifndef MM3D_Z_EN_ENCOUNT3_H
#define MM3D_Z_EN_ENCOUNT3_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnEncount3;

typedef void (*EnEncount3ActionFunc)(struct EnEncount3*, PlayState*);

typedef struct EnEncount3 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnEncount3ActionFunc actionFunc;
    /* 0x1FC */ u8 unk148;
    /* 0x1FE */ s16 unk14A;
    /* 0x200 */ char pad14C[0x2];
    /* 0x202 */ s16 unk14E;
    /* 0x204 */ s16 unk150;
    /* 0x206 */ s16 unk152;
    /* 0x208 */ s16 childActorId;
    /* 0x20A */ s16 unk156;
    /* 0x20C */ s16 childParams;
    /* 0x20E */ s16 csId;
    /* 0x210 */ s16 switchFlag;
    /* 0x212 */ s16 timer;
    /* 0x214 */ f32 unk160;
    /* 0x218 */ f32 unk164;
    /* 0x21C */ f32 unk168;
    /* 0x220 */ f32 unk16C;
    /* 0x224 */ f32 unk170;
    /* 0x228 */ f32 unk174;
    /* 0x22C */ f32 unk178;
    /* 0x230 */ Actor* child;
    /* 0x234 */ char unk_234[0x5C];
    /* 0x290 */ u8 unk_290; // cleared when the spawn finishes (MM3D only)
} EnEncount3;

void func_809AD084(EnEncount3* self, PlayState* play); // 0x37C988
void func_809AD194(EnEncount3* self, PlayState* play); // 0x336FFC
void func_809AD1EC(EnEncount3* self, PlayState* play); // 0x2FBC10

#ifdef __cplusplus
}
#endif

#endif
