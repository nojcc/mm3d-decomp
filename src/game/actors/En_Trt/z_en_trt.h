// Kotake at the potion shop. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Trt/z_en_trt.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TRT_H
#define MM3D_Z_EN_TRT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTrt;

typedef void (*EnTrtActionFunc)(struct EnTrt*, PlayState*);

typedef enum EnTrtCutsceneState {
    /* 0 */ ENTRT_CUTSCENESTATE_STOPPED,
    /* 1 */ ENTRT_CUTSCENESTATE_WAITING,
    /* 2 */ ENTRT_CUTSCENESTATE_PLAYING_SPECIAL, // Used to do/set extra flags (such as waiting mid animation)
    /* 3 */ ENTRT_CUTSCENESTATE_PLAYING
} EnTrtCutsceneState;

typedef struct EnTrt {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ EnTrtActionFunc actionFunc;
    /* 0x01FC */ char unk_1FC[0xD7C];
    /* 0x0F78 */ u16 cutsceneState;
    /* 0x0F7A */ char unk_F7A[0xA0];
    /* 0x101A */ s16 blinkTimer;
    /* 0x101C */ s16 eyeTexIndex;
    /* 0x101E */ char unk_101E[0x6];
    /* 0x1024 */ s16 csId;
    /* 0x1026 */ char unk_1026[0x24];
    /* 0x104A */ u16 textId;
    /* 0x104C */ u16 prevTextId;
} EnTrt;

#define WEEKEVENTREG_FAILED_RECEIVED_RED_POTION_FOR_KOUME_SHOP PACK_WEEKEVENTREG_FLAG(85, 0x08)

void EnTrt_EndInteraction(PlayState* play, EnTrt* self);        // 0x2ED4EC
void EnTrt_TryToGiveRedPotion(EnTrt* self, PlayState* play);    // 0x43AC6C
void EnTrt_GiveRedPotionForKoume(EnTrt* self, PlayState* play); // 0x2ED2EC
void EnTrt_EndConversation(EnTrt* self, PlayState* play);       // 0x29BC54

#ifdef __cplusplus
}
#endif

#endif
