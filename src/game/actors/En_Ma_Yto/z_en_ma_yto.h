// Cremia actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MA_YTO_H
#define MM3D_Z_EN_MA_YTO_H

#include "global.h"
#include "game/actors/En_Ma_Yts/z_en_ma_yts.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMaYto;

typedef void (*EnMaYtoActionFunc)(struct EnMaYto*, PlayState*);

typedef struct EnMaYto {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ EnMaYtoActionFunc actionFunc;
    /* 0x480 */ char unk_480[0x9DA];
    /* 0xE5A */ s16 unk310; // mm's names, after their offsets there
    /* 0xE5C */ char unk_E5C[0x2];
    /* 0xE5E */ s16 overrideEyeTexIndex;
    /* 0xE60 */ s16 mouthTexIndex;
    /* 0xE62 */ char unk_E62[0x4];
    /* 0xE66 */ s16 unk31E;
    /* 0xE68 */ char unk_E68[0x2];
    /* 0xE6A */ u16 textId;
} EnMaYto;

#define BOMBERS_NOTEBOOK_EVENT_MET_CREMIA 6

s32 EnMaYto_TryFindRomani(EnMaYto* self, PlayState* play); // 0x4065DC
void EnMaYto_DinnerWait(EnMaYto* self, PlayState* play);   // 0x4DA660
void EnMaYto_InitFaceExpression(EnMaYto* self);            // 0x4DB948
void EnMaYto_ChooseAction(EnMaYto* self, PlayState* play); // 0x4CDBA4
s32 EnMaYto_HasSpokenToPlayer(void);
void EnMaYto_SetTalkedFlag(void);                                         // 0x4E34C4
void EnMaYto_DinnerStartDialogue(EnMaYto* self, PlayState* play);         // 0x4F9F88
void EnMaYto_AfterMilkRunInit(EnMaYto* self, PlayState* play);            // 0x4EA754
void EnMaYto_AfterMilkRunDialogueHandler(EnMaYto* self, PlayState* play); // 0x4CB70C
void EnMaYto_PostMilkRunWaitDialogueEnd(EnMaYto* self, PlayState* play);  // 0x3FE370

#ifdef __cplusplus
}
#endif

#endif
