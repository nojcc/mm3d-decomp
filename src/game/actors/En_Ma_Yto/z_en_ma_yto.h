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
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x1F4];
    /* 0x47C */ EnMaYtoActionFunc actionFunc;
    /* 0x480 */ ColliderCylinder collider;
    /* 0x4D8 */ NpcInteractInfo interactInfo;
    /* 0x500 */ char unk_500[0x958];
    /* 0xE58 */ s16 type;
    /* 0xE5A */ s16 unk310; // mm's names, after their offsets there
    /* 0xE5C */ s16 animIndex;
    /* 0xE5E */ s16 overrideEyeTexIndex;
    /* 0xE60 */ s16 mouthTexIndex;
    /* 0xE62 */ s16 eyeTexIndex;
    /* 0xE64 */ s16 blinkTimer;
    /* 0xE66 */ s16 unk31E;
    /* 0xE68 */ s16 unk320;
    /* 0xE6A */ u16 textId;
} EnMaYto;

typedef enum EnMaYtoType {
    /* 0 */ MA_YTO_TYPE_DEFAULT, // Strokes cow on day 1
    /* 1 */ MA_YTO_TYPE_BARN,
    /* 2 */ MA_YTO_TYPE_DINNER,
    /* 3 */ MA_YTO_TYPE_AFTERMILKRUN, // After Milk Run minigame
    /* 4 */ MA_YTO_TYPE_4
} EnMaYtoType;

#define BOMBERS_NOTEBOOK_EVENT_MET_CREMIA 6
#define BOMBERS_NOTEBOOK_EVENT_ESCORTED_CREMIA 0x29       // MM3D's number; mm's is 0x1F
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_ROMANIS_MASK 0x2A // MM3D's number; mm's is 0x20

#define CREMIA_ANIM_0 0
#define CREMIA_ANIM_1 1
#define CREMIA_ANIM_11 11
#define CREMIA_ANIM_18 18
#define CREMIA_ANIM_20 20
#define CREMIA_ANIM_22 22
#define CREMIA_ANIM_24 24                                  // MM3D only
#define CREMIA_ANIM_HUG_START ((struct AnimationHeader*)1) // an index; mm's gCremiaHugStartAnim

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
void EnMaYto_PostMilkRunGiveReward(EnMaYto* self, PlayState* play);       // 0x45BB78
void EnMaYto_PostMilkRunExplainReward(EnMaYto* self, PlayState* play);    // 0x4B9958
void EnMaYto_WarmFuzzyFeelingCs(EnMaYto* self, PlayState* play);          // 0x2E3E80
// What EnMaYto_ChangeAnim plays: an animation by index, its mode and its morph frames.
typedef struct EnMaYtoAnimInfo {
    /* 0x0 */ u8 animation;
    /* 0x1 */ u8 mode;
    /* 0x4 */ f32 playSpeed;
    /* 0x8 */ f32 morphFrames;
} EnMaYtoAnimInfo; // size = 0xC

extern EnMaYtoAnimInfo D_0067CF5C[];

void EnMaYto_ChangeAnim(EnMaYto* self, s32 animIndex);                // 0x32D604
void EnMaYto_SetupDefaultWait(EnMaYto* self);                         // 0x4F5684
void EnMaYto_BeginWarmFuzzyFeelingCs(EnMaYto* self, PlayState* play); // 0x42D170
void EnMaYto_DefaultWait(EnMaYto* self, PlayState* play);             // 0x4B9620
void FUN_0045b8f4(EnMaYto* self, PlayState* play);                    // 0x45B8F4

extern u16 sEnMaYtoCueId; // 0x0067CF14, mm's sCueId

static inline void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

static inline void EnMaYto_SetupPostMilkRunWaitDialogueEnd(EnMaYto* self) {
    self->actionFunc = EnMaYto_PostMilkRunWaitDialogueEnd;
}

#ifdef __cplusplus
}
#endif

#endif
