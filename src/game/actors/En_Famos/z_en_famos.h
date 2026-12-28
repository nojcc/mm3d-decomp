// Death Armos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Famos/z_en_famos.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FAMOS_H
#define MM3D_Z_EN_FAMOS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnFamos;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Famos/z_en_famos.c.
typedef enum {
    /* 0 */ FAMOS_ANIMATED_MAT_NORMAL, // normal is greenish
    /* 1 */ FAMOS_ANIMATED_MAT_FLIPPED // flipped is orange/yellowish
} FamosAnimatedMatArrayIndexes;

typedef void (*EnFamosActionFunc)(struct EnFamos*, PlayState*);

typedef struct EnFamos {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x268];
    /* 0x4EC */ EnFamosActionFunc actionFunc;
    /* 0x4F0 */ u8 animatedMaterialIndex;
    /* 0x4F1 */ char unk_4F1[0x3];
    /* 0x4F4 */ s16 stateTimer;
    /* 0x4F6 */ s16 debrisTimer; // also counts frames until despawning bom after death
    /* 0x4F8 */ char unk_4F8[0x8];
    /* 0x500 */ s16 unk_500; // a yaw FUN_0055d4f8 turns to
    /* 0x502 */ char unk_502[0x2];
    /* 0x504 */ f32 baseHeight;
    /* 0x508 */ char unk_508[0x4];
    /* 0x50C */ Vec3f targetDest;
    /* 0x518 */ char unk_518[0x10];
    /* 0x528 */ u8 collider1AtFlags; // mm's collider1.base.atFlags
    /* 0x529 */ char unk_529[0x57];
    /* 0x580 */ u8 collider2AtFlags; // mm's collider2.base.atFlags
} EnFamos;

void EnFamos_Attack(EnFamos* self, PlayState* play);         // 0x272010
void EnFamos_AttackAim(EnFamos* self, PlayState* play);      // 0x3BAE3C
void EnFamos_FinishAttack(EnFamos* self, PlayState* play);   // 0x55C3F0
void EnFamos_AttackRebound(EnFamos* self, PlayState* play);  // 0x522094
void EnFamos_DeathExplosion(EnFamos* self, PlayState* play); // 0x2A419C
void EnFamos_DeathSlam(EnFamos* self, PlayState* play);      // 0x24F66C
void FUN_0030b8ec(Actor* thisx);                             // 0x30B8EC: stops it at its base height
void FUN_0055d4f8(EnFamos* self, PlayState* play);           // 0x55D4F8
void FUN_0056cba4(EnFamos* self, PlayState* play);           // 0x56CBA4

#ifdef __cplusplus
}
#endif

#endif
