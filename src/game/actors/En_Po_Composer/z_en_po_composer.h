// Sharp the elder. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Po_Composer/z_en_po_composer.h, as far as EnPoComposer_StartCutscene reads it.
#ifndef MM3D_Z_EN_PO_COMPOSER_H
#define MM3D_Z_EN_PO_COMPOSER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPoComposer;

typedef void (*EnPoComposerActionFunc)(struct EnPoComposer*, PlayState*);

#define SHARP_CS_MAX 4

#define POE_COMPOSER_ANIM_STILL 0

typedef struct EnPoComposer {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC8];
    /* 0x2C0 */ SkelAnime skelAnime;
    /* 0x34C */ char unk_34C[0x4];
    /* 0x350 */ EnPoComposerActionFunc actionFunc;
    /* 0x354 */ char unk_354[0x50];
    /* 0x3A4 */ s32 sharpCsNum;
    /* 0x3A8 */ char unk_3A8[0x6E8];
    /* 0xA90 */ s16 csIds[SHARP_CS_MAX];
    /* 0xA98 */ s16 actionTimer;
    /* 0xA9A */ u16 unk_A9A;
    /* 0xA9C */ s16 inCutscene;        // mm's inCutscene, at this offset
    /* 0xA9E */ s16 visible;           // mm's name
    /* 0xAA0 */ u16 cueId;             // mm's name
    /* 0xAA2 */ Color_RGBA8 mainAlpha; // mm's name; eyeColor, its union in mm, is at 0xAA6 here
} EnPoComposer;

extern AnimationInfo sEnPoComposerAnimationInfo[]; // 0x0068124C, mm's sAnimationInfo

void FUN_0045cce0(EnPoComposer* self, PlayState* play);                 // 0x45CCE0 mm's EnPoComposer_AwaitPlayer
void EnPoComposer_StartCutscene(EnPoComposer* self, PlayState* play);   // 0x4E3958
void EnPoComposer_StartedCutscene(EnPoComposer* self, PlayState* play); // 0x430224
void EnPoComposer_IdleStill(EnPoComposer* self, PlayState* play);       // 0x400604
void EnPoComposer_Appear(EnPoComposer* self, PlayState* play);          // 0x45CD14
void FUN_004e39d8(SkelAnime* skelAnime, AnimationInfo* animationInfo, s32 animIndex); // 0x4E39D8

#ifdef __cplusplus
}
#endif

#endif
