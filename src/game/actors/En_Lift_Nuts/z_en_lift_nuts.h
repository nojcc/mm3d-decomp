// A Deku scrub who lifts the player. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.h, as far as EnLiftNuts_MovePlayerToActor reads it.
#ifndef MM3D_Z_EN_LIFT_NUTS_H
#define MM3D_Z_EN_LIFT_NUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnLiftNuts;

typedef void (*EnLiftNutsActionFunc)(struct EnLiftNuts*, PlayState*);

typedef struct EnLiftNuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ SkelAnime skelAnime;
    /* 0x2D8 */ char unk_2D8[0x4];
    /* 0x2DC */ EnLiftNutsActionFunc actionFunc;
    /* 0x2E0 */ Vec3f waypointPos;
} EnLiftNuts;

#define ENLIFTNUTS_MINIGAME_STATE_RUNNING 2

void EnLiftNuts_Hide(EnLiftNuts* self, PlayState* play);              // 0x45AFA0
void EnLiftNuts_SpawnDust(EnLiftNuts* self, PlayState* play);         // 0x47F898
void EnLiftNuts_SetupIdle(EnLiftNuts* self, PlayState* play);         // 0x4EA6E0
void EnLiftNuts_Move(EnLiftNuts* self, PlayState* play);              // 0x39DEC0
void EnLiftNuts_MovePlayerToActor(EnLiftNuts* self, PlayState* play); // 0x50C6C4
void EnLiftNuts_RunGame(EnLiftNuts* self, PlayState* play);           // 0x39DCC8
void EnLiftNuts_StartGame(EnLiftNuts* self, PlayState* play);         // 0x4F9F04

#ifdef __cplusplus
}
#endif

#endif
