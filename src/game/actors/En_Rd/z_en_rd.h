// A ReDead or Gibdo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Rd/z_en_rd.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_RD_H
#define MM3D_Z_EN_RD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnRd;

typedef void (*EnRdActionFunc)(struct EnRd*, PlayState*);

typedef struct EnRd {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8C];
    /* 0x284 */ EnRdActionFunc actionFunc;
    /* 0x288 */ char unk_288[0x806];
    /* 0xA8E */ s16 stunTimer;
    /* 0xA90 */ char unk_A90[0x8];
    /* 0xA98 */ s16 sunsSongStunTimer;
    /* 0xA9A */ char unk_A9A[0x7];
    /* 0xAA1 */ u8 stunnedBySunsSong;
    /* 0xAA2 */ char unk_AA2[0x6];
    /* 0xAA8 */ u8 action;
    /* 0xAA9 */ u8 damageEffect;
} EnRd;

#define EN_RD_ACTION_STUNNED 1
#define EN_RD_DMGEFF_STUN 1
#define EN_RD_DMGEFF_ZORA_MAGIC 12

#define NA_SE_EN_LIGHT_ARROW_HIT 0x100049E

void EnRd_Stunned(EnRd* self, PlayState* play); // 0x4015B4

#ifdef __cplusplus
}
#endif

#endif
