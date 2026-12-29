// Romani at the ranch on day one, who teaches Epona's Song. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ma4/z_en_ma4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MA4_H
#define MM3D_Z_EN_MA4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ACTOR_EN_MA4 0x139 // MM3D's id for the N64 game's ACTOR_EN_MA4 (0x1A4)

struct EnMa4;

typedef void (*EnMa4ActionFunc)(struct EnMa4*, PlayState*);

typedef struct EnMa4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0x1F4];
    /* 0x47C */ EnMa4ActionFunc actionFunc;
    /* 0x480 */ char unk_480[0x58];
    /* 0x4D8 */ NpcInteractInfo interactInfo;
    /* 0x500 */ char unk_500[0xA3A];
    /* 0xF3A */ s16 type;
    /* 0xF3C */ char unk_F3C[0x4];
    /* 0xF40 */ s16 poppedBalloonCounter;
    /* 0xF42 */ s16 hasBow;
    /* 0xF44 */ s16 animTimer;
    /* 0xF46 */ u16 textId;
} EnMa4;

#define MA4_TYPE_ALIENS_WON 2

// MM3D's limb numbers.
#define ROMANI_LIMB_TORSO 11
#define ROMANI_LIMB_HEAD 12

#define ENMA4_ANIM_1 1
#define ENMA4_ANIM_4 4
#define ENMA4_ANIM_7 7
#define ENMA4_ANIM_15 15

// What EnMa4_ChangeAnim plays: an animation by index, its mode and its morph frames.
typedef struct EnMa4AnimInfo {
    /* 0x0 */ u8 animation;
    /* 0x1 */ u8 mode;
    /* 0x4 */ f32 playSpeed;
    /* 0x8 */ f32 morphFrames;
} EnMa4AnimInfo; // size = 0xC

extern EnMa4AnimInfo D_0067C8DC[];

void EnMa4_ChangeAnim(EnMa4* self, s32 animIndex);                              // 0x2A2E50
void EnMa4_DialogueHandler(EnMa4* self, PlayState* play);                       // 0x2E32B8
void EnMa4_EndEponasSongCs(EnMa4* self, PlayState* play);                       // 0x4E3400
void EnMa4_HorsebackGameWait(EnMa4* self, PlayState* play);                     // 0x39E484
void FUN_004da640(EnMa4* self, PlayState* play);                                // 0x4DA640
void EnMa4_BeginEponasSongCs(EnMa4* self, PlayState* play);                     // 0x4F5614
void EnMa4_EponasSongCs(EnMa4* self, PlayState* play);                          // 0x49FEEC
void EnMa4_HorsebackGameEnd(EnMa4* self, PlayState* play);                      // 0x45B7E0
s32 EnMa4_OverrideLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2F0190

#ifdef __cplusplus
}
#endif

#endif
