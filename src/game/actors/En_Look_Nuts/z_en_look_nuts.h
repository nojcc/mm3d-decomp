// The Deku Palace's patrolling Deku Guard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Look_Nuts/z_en_look_nuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_LOOK_NUTS_H
#define MM3D_Z_EN_LOOK_NUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnLookNuts;

typedef void (*EnLookNutsActionFunc)(struct EnLookNuts*, PlayState*);

#define WEEKEVENTREG_17_04 PACK_WEEKEVENTREG_FLAG(17, 0x04)

#define DEKU_PALACE_GUARD_LIMB_MAX 9 // MM3D's skeleton

#define LOOKNUTS_GET_SPAWN_INDEX(thisx) (((thisx)->params >> 0xC) & 0xF)
#define LOOKNUTS_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define LOOKNUTS_GET_PATH_INDEX(thisx) (((thisx)->params >> 0x7) & 0x1F)

#define LOOKNUTS_SWITCH_FLAG_NONE 0x7F
#define LOOKNUTS_PATH_INDEX_NONE 0x1F

typedef enum {
    /* 0 */ PALACE_GUARD_PATROLLING,
    /* 1 */ PALACE_GUARD_WAITING,
    /* 2 */ PALACE_GUARD_RUNNING_TO_PLAYER,
    /* 3 */ PALACE_GUARD_CAUGHT_PLAYER
} PalaceGuardState;

typedef struct EnLookNuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ SkelJoint jointTable[DEKU_PALACE_GUARD_LIMB_MAX];
    /* 0x458 */ SkelJoint morphTable[DEKU_PALACE_GUARD_LIMB_MAX];
    /* 0x62C */ void* model;         // MM3D's: FUN_001f4fec's
    /* 0x630 */ char unk_630[0x1F0]; // MM3D's: set up by SkelAnime_SetFaceAnimations from skelAnime
    /* 0x820 */ EnLookNutsActionFunc actionFunc;
    /* 0x824 */ Path* path;
    /* 0x828 */ s16 waypointIndex;
    /* 0x82A */ s16 eyeState;
    /* 0x82C */ s16 blinkTimer;
    /* 0x82E */ s16 eventTimer;
    /* 0x830 */ s16 state;
    /* 0x832 */ s16 switchFlag;
    /* 0x834 */ s16 pathIndex;
    /* 0x836 */ s16 isPlayerDetected;
    /* 0x838 */ s16 waitTimer;
    /* 0x83A */ s16 spawnIndex;
    /* 0x83C */ char unk_83C[0x4];
    /* 0x840 */ Vec3f headRot;
    /* 0x84C */ Vec3f headRotTarget;
    /* 0x858 */ ColliderCylinder collider;
} EnLookNuts;

void EnLookNuts_Init(Actor* thisx, PlayState* play);                  // 0x45AFE0
void EnLookNuts_SetupPatrol(EnLookNuts* self);                        // 0x30CCA4
void EnLookNuts_Patrol(EnLookNuts* self, PlayState* play);            // 0x573DF4
void EnLookNuts_StandAndWait(EnLookNuts* self, PlayState* play);      // 0x56FFA4
void EnLookNuts_RunToPlayer(EnLookNuts* self, PlayState* play);       // 0x24E620
void EnLookNuts_SendPlayerToSpawn(EnLookNuts* self, PlayState* play); // 0x2528E0

#ifdef __cplusplus
}
#endif

#endif
