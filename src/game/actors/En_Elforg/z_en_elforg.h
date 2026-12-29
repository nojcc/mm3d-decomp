// The Stray Fairy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Elforg/z_en_elforg.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ELFORG_H
#define MM3D_Z_EN_ELFORG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define STRAY_FAIRY_TYPE(thisx) ((thisx)->params & 0xF)
#define STRAY_FAIRY_TYPE_FAIRY_FOUNTAIN 1
#define STRAY_FAIRY_TYPE_RETURNING_TO_FOUNTAIN 8
#define STRAY_FAIRY_FLAG_MOVES_QUICKLY_TO_HOME (1 << 0)

struct EnElforg;

typedef void (*EnElforgActionFunc)(struct EnElforg*, PlayState*);

typedef struct EnElforg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x390]; // the rest of skelAnime and mm's jointTable
    /* 0x614 */ ColliderCylinder collider;
    /* 0x66C */ Actor* enemy; // the enemy holding the fairy (EnElforg_SetupTrappedByEnemy)
    /* 0x670 */ u16 strayFairyFlags;
    /* 0x672 */ char unk_672[0x6];
    /* 0x678 */ s32 timer;
    /* 0x67C */ s32 secondaryTimer;
    /* 0x680 */ f32 targetSpeedXZ;
    /* 0x684 */ f32 targetDistanceFromHome;
    /* 0x688 */ EnElforgActionFunc actionFunc;
} EnElforg; // size = 0x68C

void EnElforg_InitializeParams(EnElforg* self);                          // 0x418734
void EnElforg_SpawnSparkles(EnElforg* self, PlayState* play, s32 life);  // 0x47C080
void EnElforg_FreeFloating(EnElforg* self, PlayState* play);             // 0x25A378
void EnElforg_TrappedByEnemy(EnElforg* self, PlayState* play);           // 0x340088
void EnElforg_MoveToTargetFairyFountain(EnElforg* self, Vec3f* homePos); // 0x3774B8
void EnElforg_TurnInFairy(EnElforg* self, PlayState* play);              // 0x342678
void EnElforg_Draw(Actor* thisx, PlayState* play);                       // 0x424D18

static inline void EnElforg_CirclePlayer(EnElforg* self, PlayState* play) {
    s32 pad;
    Actor* playerActor = &GET_PLAYER(play)->actor;
    Player* player = GET_PLAYER(play);
    f32 orbitRadius;

    SkelAnime_Update(&self->skelAnime);

    if (GET_PLAYER_FORM == PLAYER_FORM_GORON) {
        orbitRadius = 40.0f;
    } else {
        orbitRadius = 20.0f;
    }

    self->actor.world.pos.x = (Math_SinS(self->timer * 0x1000) * orbitRadius) + playerActor->world.pos.x;
    self->actor.world.pos.z = (Math_CosS(self->timer * 0x1000) * orbitRadius) + playerActor->world.pos.z;
    CopyF32(&self->actor.world.pos.y, &FUN_0022323c(player, PLAYER_BODYPART_WAIST)->y);

    EnElforg_SpawnSparkles(self, play, 16);
}

#ifdef __cplusplus
}
#endif

#endif
