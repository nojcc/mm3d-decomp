// Romani at the ranch. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ma_Yts/z_en_ma_yts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MA_YTS_H
#define MM3D_Z_EN_MA_YTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMaYts;

typedef void (*EnMaYtsActionFunc)(struct EnMaYts*, PlayState*);

#define EN_MA_YTS_GET_TYPE(thisx) (((thisx)->params & 0xF000) >> 12)

typedef enum EnMaYtsType {
    /* 0 */ MA_YTS_TYPE_BARN,
    /* 1 */ MA_YTS_TYPE_SITTING,
    /* 2 */ MA_YTS_TYPE_SLEEPING,
    /* 3 */ MA_YTS_TYPE_ENDCREDITS
} EnMaYtsType;

typedef struct EnMaYts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x1F4];
    /* 0x47C */ EnMaYtsActionFunc actionFunc;
    /* 0x480 */ ColliderCylinder collider;
    /* 0x4D8 */ NpcInteractInfo interactInfo;
    /* 0x500 */ char unk_500[0xA28];
    /* 0xF28 */ s16 blinkTimer;
    /* 0xF2A */ s16 overrideEyeTexIndex; // If non-zero, then this index will be used instead of eyeTexIndex
    /* 0xF2C */ s16 eyeTexIndex;
    /* 0xF2E */ s16 unk_F2E; // mm's unk_32C
    /* 0xF30 */ s16 mouthTexIndex;
    /* 0xF32 */ char unk_F32[0x4];
    /* 0xF36 */ s16 endCreditsFlag;
    /* 0xF38 */ s16 hasBow;
    /* 0xF3A */ u16 textId;
} EnMaYts;

#define BOMBERS_NOTEBOOK_EVENT_MET_ROMANI 5

#define ENMATYS_ANIM_0 0
#define ENMATYS_ANIM_2 2
#define ENMATYS_ANIM_5 5
#define ENMATYS_ANIM_20 20
#define ENMATYS_ANIM_22 22 // MM3D's index where mm's EnMaYts_EndCreditsHandler has ENMATYS_ANIM_12

#define CS_CMD_ACTOR_CUE_120 120

extern u16 sEnMaYtsCueId; // 0x0067D0A8, mm's sCueId (an s16 there)

void EnMaYts_StartDialogue(EnMaYts* self, PlayState* play);   // 0x42D420
void EnMaYts_DialogueHandler(EnMaYts* self, PlayState* play); // 0x39EE1C
// What EnMaYts_ChangeAnim plays: an animation by index, its mode and its morph frames.
typedef struct EnMaYtsAnimInfo {
    /* 0x0 */ u8 animation;
    /* 0x1 */ u8 mode;
    /* 0x4 */ f32 playSpeed;
    /* 0x8 */ f32 morphFrames;
} EnMaYtsAnimInfo; // size = 0xC

extern EnMaYtsAnimInfo D_0067D0F0[];

void EnMaYts_ChangeAnim(EnMaYts* self, s32 animIndex);          // 0x334A14
void EnMaYts_EndCreditsHandler(EnMaYts* self, PlayState* play); // 0x2E4044

#ifdef __cplusplus
}
#endif

#endif
