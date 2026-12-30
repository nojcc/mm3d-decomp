// The Stalchild, the skeleton that rises from the ground. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Skb/z_en_skb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SKB_H
#define MM3D_Z_EN_SKB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSkb;

typedef void (*EnSkbActionFunc)(struct EnSkb*, PlayState*);

#define ENSKB_BODYPART_MAX 14 // mm's enum EnSkbBodyPart

typedef struct EnSkb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ ColliderJntSph collider;
    /* 0x2A8 */ char unk_2A8[0xA0];
    /* 0x348 */ EnSkbActionFunc actionFunc;
    /* 0x34C */ char unk_34C[0x8];
    /* 0x354 */ Vec3f bodyPartsPos[ENSKB_BODYPART_MAX];
    /* 0x3FC */ s32 bodyPartsCount;
    /* 0x400 */ char unk_400[0xBC8];
    /* 0xFC8 */ s16 unk_FC8; // mm's unk_3D0
    /* 0xFCA */ s16 drawDmgEffTimer;
    /* 0xFCC */ char unk_FCC[0x4];
    /* 0xFD0 */ s16 unk_FD0; // mm's unk_3D8
    /* 0xFD2 */ char unk_FD2[0x2];
    /* 0xFD4 */ s16 unk_FD4; // mm's unk_3DC
    /* 0xFD6 */ s16 unk_FD6; // mm's unk_3DE
    /* 0xFD8 */ s16 unk_FD8; // mm's unk_3E0
    /* 0xFDA */ s16 unk_FDA; // mm's unk_3E2
    /* 0xFDC */ char unk_FDC[0x3];
    /* 0xFDF */ u8 blinkTimer;  // FUN_002e7fa8 counts it
    /* 0xFE0 */ Actor* unk_FE0; // FUN_004a27b4 keeps the actor it spawns for the body parts here (0x4A283C)
} EnSkb;

void FUN_002e7fa8(EnSkb* self, PlayState* play);                // 0x2E7FA8, mm's func_80995190
void func_80995A30(EnSkb* self);                                // 0x367E1C
void FUN_004a50b4(EnSkb* self);                                 // 0x4A50B4, mm's func_8099504C
void func_80995244(EnSkb* self, PlayState* play);               // 0x45E824
void FUN_00268d9c(EnSkb* self, PlayState* play);                // 0x268D9C
void FUN_00268ef8(EnSkb* self, PlayState* play);                // 0x268EF8
void FUN_003a77f4(EnSkb* self, PlayState* play);                // 0x3A77F4
void func_80995818(EnSkb* self, PlayState* play);               // 0x329990
void func_8099571C(EnSkb* self);                                // 0x431FB4
void func_809947B0(PlayState* play, EnSkb* self, Vec3f* inPos); // 0x374DF4
void func_80994DA8(EnSkb* self, PlayState* play);               // 0x2EEDC0
void func_809960AC(EnSkb* self, PlayState* play);               // 0x2B7124
void func_80996284(EnSkb* self, PlayState* play);               // 0x268D44
void FUN_00367d50(EnSkb* self, PlayState* play);                // 0x367D50, mm's func_809964A0

void func_80996BEC(EnSkb* self, PlayState* play);                                 // 0x4A4F74
void EnSkb_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2AF9B0

#ifdef __cplusplus
}
#endif

#endif
