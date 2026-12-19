// The bee. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bee/z_en_bee.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_BEE_H
#define MM3D_Z_EN_BEE_H

#include "global.h"
#include "grezzo/class_0063a3b8.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnBee;

typedef void (*EnBeeActionFunc)(struct EnBee*, PlayState*);

typedef struct EnBee {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk63A3B8 skelAnime;
    /* 0x258 */ char unk_258[0x3C0];
    /* 0x618 */ EnBeeActionFunc actionFunc;
    /* 0x61C */ s16 attackDelayTimer;
    /* 0x61E */ s16 sfxHitTimer;
    /* 0x620 */ s16 isHostile; // set and not used
    /* 0x622 */ char unk_622[0xE];
    /* 0x630 */ u8 instanceId; // MM3D's is a byte (mm's an s32)
    /* 0x631 */ char unk_631[0x3];
    /* 0x634 */ Vec3f targetPos[2];
} EnBee;

void EnBee_FlyIdle(EnBee* self, PlayState* play); // 0x55E978

#ifdef __cplusplus
}
#endif

#endif
