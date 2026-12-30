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
    /* 0x284 */ char unk_284[0x260];
    /* 0x4E4 */ struct AnimPlayer* unk_4E4;
    /* 0x4E8 */ char unk_4E8[0x4];
    /* 0x4EC */ EnFamosActionFunc actionFunc;
    /* 0x4F0 */ u8 animatedMaterialIndex;
    /* 0x4F1 */ char unk_4F1[0x1];
    /* 0x4F2 */ s16 hoverTimer;
    /* 0x4F4 */ s16 stateTimer;
    /* 0x4F6 */ s16 debrisTimer; // also counts frames until despawning bom after death
    /* 0x4F8 */ char unk_4F8[0x6];
    /* 0x4FE */ s16 flipRot;
    /* 0x500 */ s16 unk_500; // a yaw FUN_0055d4f8 turns to
    /* 0x502 */ char unk_502[0x2];
    /* 0x504 */ f32 baseHeight;
    /* 0x508 */ f32 aggroDistance;
    /* 0x50C */ Vec3f targetDest;
    /* 0x518 */ ColliderCylinder collider1;
    /* 0x570 */ ColliderCylinder collider2;
} EnFamos;

void FUN_0048ff38(EnFamos* self);                                          // 0x48FF38: mm's EnFamos_SetupAttackAim
s32 FUN_004de2c0(CollisionContext* colCtx, CollisionPoly* poly, s32 bgId); // 0x4DE2C0
void EnFamos_Chase(EnFamos* self, PlayState* play);                        // 0x24EF58
void EnFamos_Attack(EnFamos* self, PlayState* play);                       // 0x272010
void EnFamos_AttackAim(EnFamos* self, PlayState* play);                    // 0x3BAE3C
void EnFamos_FinishAttack(EnFamos* self, PlayState* play);                 // 0x55C3F0
void EnFamos_AttackRebound(EnFamos* self, PlayState* play);                // 0x522094
void EnFamos_DeathExplosion(EnFamos* self, PlayState* play);               // 0x2A419C
void EnFamos_DeathSlam(EnFamos* self, PlayState* play);                    // 0x24F66C
void FUN_0030b8ec(Actor* thisx);                                           // 0x30B8EC: stops it at its base height
void FUN_0055d4f8(EnFamos* self, PlayState* play);                         // 0x55D4F8
void FUN_005582bc(EnFamos* self, PlayState* play);                         // 0x5582BC: rises, then chases or attacks
void FUN_0056cba4(EnFamos* self, PlayState* play);                         // 0x56CBA4: waits for the player
void FUN_003798e8(EnFamos* self);                                          // 0x3798E8: where mm has EnFamos_SetupAttack

#ifdef __cplusplus
}
#endif

#endif
