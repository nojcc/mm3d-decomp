// The Deku King in his palace. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dnq/z_en_dnq.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNQ_H
#define MM3D_Z_EN_DNQ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDnq;

typedef void (*EnDnqActionFunc)(struct EnDnq*, PlayState*);

#define DEKU_KING_LIMB_MAX 31 // MM3D's count

typedef struct EnDnq {
    /* 0x000 */ Actor actor;                               // mm's picto.actor; PictoActor starts at the actor here
    /* 0x1F8 */ s32 (*validationFunc)(PlayState*, Actor*); // mm's picto.validationFunc
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ SkelJoint jointTable[DEKU_KING_LIMB_MAX];
    /* 0x8D4 */ SkelJoint morphTable[DEKU_KING_LIMB_MAX];
    /* 0xF20 */ EnDnqActionFunc actionFunc;
    /* 0xF24 */ ColliderCylinder collider;
    /* 0xF7C */ char unk_F7C[0x4];
    /* 0xF80 */ s32 msgScriptPos;
    /* 0xF84 */ char unk_F84[0xC];
    /* 0xF90 */ u16 unk_37C; // mm's name, after its offset there
    /* 0xF92 */ char unk_F92[0x2];
    /* 0xF94 */ MsgScript* msgScript;
    /* 0xF98 */ char unk_F98[0x2];
    /* 0xF9A */ s16 unk_386; // mm's name, after its offset there
    /* 0xF9C */ char unk_F9C[0x10];
    /* 0xFAC */ s32 animIndex;
    /* 0xFB0 */ char unk_FB0[0x8];
    /* 0xFB8 */ s32 unk_3A4; // mm's name, after its offset there
    /* 0xFBC */ char unk_FBC[0x6];
    /* 0xFC2 */ s16 unk_FC2; // the cutscene id of j_sc1st33_deku_king.jdb
} EnDnq;

extern ColliderCylinderInit sEnDnqCylinderInit;      // 0x006740D8, mm's sCylinderInit
extern CollisionCheckInfoInit2 sEnDnqColChkInfoInit; // 0x00674110, mm's sColChkInfoInit
extern const char D_006244C4[];                      // "j_sc1st33_deku_king.jdb"

void EnDnq_Init(Actor* thisx, PlayState* play);   // 0x31EBD4
s32 FUN_002b4f14(EnDnq* self, s32 animIndex);     // 0x2B4F14, mm's EnDnq_ChangeAnim
s32 FUN_0052c3e0(PlayState* play, Actor* thisx);  // 0x52C3E0, mm's EnDnq_ValidatePictograph
void func_80A52DC8(EnDnq* self, PlayState* play); // 0x52C4C0
void FUN_0031ed60(Actor* thisx, PlayState* play); // 0x31ED60, mm's EnDnq_Destroy

#ifdef __cplusplus
}
#endif

#endif
