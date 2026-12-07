// The Bomb Shop and Goron shop clerks. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Sob1/z_en_sob1.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SOB1_H
#define MM3D_Z_EN_SOB1_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSob1;

typedef void (*EnSob1ActionFunc)(struct EnSob1*, PlayState*);

typedef struct EnSob1 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ EnSob1ActionFunc actionFunc;
    /* 0x288 */ char unk_288[0xA22];
    /* 0xCAA */ s16 cutsceneState;
    /* 0xCAC */ s16 csId;
    /* 0xCAE */ char unk_CAE[0x4];
    /* 0xCB2 */ s16 lookToShopkeeperCsId;
} EnSob1;

typedef enum EnSob1CutsceneState {
    /* 0 */ ENSOB1_CUTSCENESTATE_STOPPED,
    /* 1 */ ENSOB1_CUTSCENESTATE_WAITING,
    /* 2 */ ENSOB1_CUTSCENESTATE_PLAYING
} EnSob1CutsceneState;

void EnSob1_Walk(EnSob1* self, PlayState* play);             // 0x2EAD1C
void EnSob1_StartShopping(PlayState* play, EnSob1* self);    // 0x40E484
void EnSob1_ContinueShopping(EnSob1* self, PlayState* play); // 0x4AB6CC
void EnSob1_ItemPurchased(EnSob1* self, PlayState* play);    // 0x3B5160

#ifdef __cplusplus
}
#endif

#endif
