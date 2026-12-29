// The Swamp Tourist Center's guide. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Shn/z_en_shn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SHN_H
#define MM3D_Z_EN_SHN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnShn;

typedef void (*EnShnActionFunc)(struct EnShn*, PlayState*);

typedef struct EnShn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnShnActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x8EC];
    /* 0xAE8 */ u16 unk_1D8; // mm's name, after its offset there; likewise below
    /* 0xAEA */ char unk_AEA[0x2];
    /* 0xAEC */ MsgScript* msgScript;
    /* 0xAF0 */ s32 msgScriptPos;
    /* 0xAF4 */ Player* shnPlayerRef;
    /* 0xAF8 */ char unk_AF8[0x16];
    /* 0xB0E */ s16 unk_2BE;
    /* 0xB10 */ char unk_B10[0x6];
    /* 0xB16 */ s16 unk_2C6; // mm's name: the step of the pictograph check, sPictographFlags' index
    /* 0xB18 */ s16 unk_2C8;
    /* 0xB1A */ char unk_B1A[0x6];
    /* 0xB20 */ f32 unk_2D0;
    /* 0xB24 */ f32 unk_2D4;
    /* 0xB28 */ MsgScriptCallback msgScriptCallback;
    /* 0xB2C */ s32 prevTalkState;
    /* 0xB30 */ char unk_B30[0xC];
    /* 0xB3C */ s32 unk_2EC;
} EnShn;

void func_80AE69E8(EnShn* self, PlayState* play); // 0x52F8B8

#ifdef __cplusplus
}
#endif

#endif
