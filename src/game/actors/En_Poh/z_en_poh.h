// The Poe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Poh/z_en_poh.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_POH_H
#define MM3D_Z_EN_POH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnPoh;

typedef void (*EnPohActionFunc)(struct EnPoh*, PlayState*);

typedef struct EnPoh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x1];
    /* 0x281 */ u8 unk_281; // MM3D's own, cleared as the Poe flees
    /* 0x282 */ char unk_282[0xA];
    /* 0x28C */ EnPohActionFunc actionFunc;
    /* 0x290 */ s8 unk_18C;  // mm's name, after its offset there
    /* 0x291 */ s8 unk_18D;  // mm's name, after its offset there; an s8 in MM3D (func_80B2C9B8 reads it with ldrsb)
    /* 0x292 */ s16 unk_18E; // mm's name, after its offset there
    /* 0x294 */ s16 unk_190; // mm's name, after its offset there
    /* 0x296 */ s16 unk_192; // mm's name, after its offset there
    /* 0x298 */ char unk_298[0x3];
    /* 0x29B */ u8 unk_197; // mm's name, after its offset there
    /* 0x29C */ u8 unk_198;
    /* 0x29D */ u8 unk_199;
    /* 0x29E */ u8 unk_19A;
    /* 0x29F */ u8 unk_19B;
    /* 0x2A0 */ char unk_2A0[0x4FC];
    /* 0x79C */ LightInfo lightInfo;
    /* 0x7B4 */ ColliderCylinder colliderCylinder;
} EnPoh;

#define NA_SE_EN_STALKIDS_APPEAR 0x10004DB
#define NA_SE_EN_PO_KANTERA 0x10004D8
#define NA_SE_EN_PO_FLY 0x10004D9  // SFX_FLAG folded in
#define NA_SE_EN_PO_AWAY 0x10004DA // SFX_FLAG folded in
#define NA_SE_EN_PO_LAUGH 0x1000554
#define NA_SE_EN_PO_BIG_CRY 0x1000650 // SFX_FLAG folded in

void func_80B2CB60(EnPoh* self);                  // 0x2C2E58
void func_80B2E230(EnPoh* self, PlayState* play); // 0x5642AC
// mm's func_80B2E3F8; byte-identical to mm's EnBigpo_ScoopSoulFadingAway.
void FUN_00380010(EnPoh* self, PlayState* play);  // 0x380010
void func_80B2D7D4(EnPoh* self, PlayState* play); // 0x2FA074
void func_80B2D980(EnPoh* self, PlayState* play); // 0x26FD64
void func_80B2DB44(EnPoh* self, PlayState* play); // 0x27B388
void func_80B2C9B8(EnPoh* self, PlayState* play); // 0x2D34F4
void func_80B2D6EC(EnPoh* self, PlayState* play); // 0x2A82A0
void func_80B2CD64(EnPoh* self, PlayState* play); // 0x24E768
void func_80B2DB44(EnPoh* self, PlayState* play); // 0x27B388
void func_80B2D300(EnPoh* self, PlayState* play); // 0x55409C
void func_80B2D140(EnPoh* self, PlayState* play); // 0x25317C
void func_80B2DD2C(EnPoh* self, PlayState* play); // 0x3BC750
void func_80B2E8E0(EnPoh* self, PlayState* play); // 0x4A347C
void func_80B2E180(EnPoh* self, PlayState* play); // 0x37FEBC

#ifdef __cplusplus
}
#endif

#endif
