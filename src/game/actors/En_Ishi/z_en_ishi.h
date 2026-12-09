// A rock or boulder that can be lifted. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ishi/z_en_ishi.h, with MM3D's offsets.
#ifndef MM3D_Z_EN_ISHI_H
#define MM3D_Z_EN_ISHI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnIshi;

typedef void (*EnIshiActionFunc)(struct EnIshi*, PlayState*);
typedef void (*EnIshiDrawFunc)(struct EnIshi*, PlayState*);
typedef void (*EnIshiSpawnFunc)(Actor*, PlayState*);

// silver boulder instead of small rock
#define ENISHI_GET_SIZE_FLAG(thisx) ((thisx)->params & 1)
#define ENISHI_GET_SPAWN_BUGS_FLAG(thisx) (((thisx)->params >> 1) & 1)
// for sitting still on rock/dirt cliffs in TF/Ikana Graveyard
#define ENISHI_GET_LEVITATE_FLAG(thisx) (((thisx)->params >> 2) & 1)
// dual objects: this actor can use field_keep or object_ishi
#define ENISHI_GET_USE_OBJECT(thisx) (((thisx)->params >> 3) & 1)
// index of a collectable item list in .data
#define ENISHI_GET_COLLECTABLE_ID(thisx) (((thisx)->params >> 4) & 7)
#define ENISHI_GET_DROP_TABLE(thisx) (((thisx)->params >> 4) & 0xF)
#define ENISHI_GET_IGNORE_DROP_TABLE_FLAG(thisx) (((thisx)->params >> 8) & 1)
// these two are the same, but are used by different subtypes
#define ENISHI_GET_COLLECTABLE_FLAG(thisx) (((thisx)->params >> 9) & 0x7F)
#define ENISHI_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 9) & 0x7F)

#define ISHI_FLAG_UNDERWATER (1 << 0)
#define ISHI_FLAG_CUTSCENE_ROCK (1 << 1)

typedef enum IshiSize {
    /* 0 */ ISHI_SIZE_SMALL_ROCK,
    /* 1 */ ISHI_SIZE_SILVER_BOULDER
} IshiSize;

// if yRot is zero, y rotation gets randomized
#define ISHI_RANDOM_ROTATION_FLAG 0

// MM3D's ids, from sObjectIds (0x0067A59A) and EnIshi_SpawnBugs (EnIshi_Idle).
#define OBJECT_ISHI 0x1F6
#define ACTOR_EN_INSECT 0x15
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Insect/z_en_insect.h.
#define ENINSECT_PARAMS(isShortLived) ((isShortLived) & 1)

typedef struct EnIshi {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ EnIshiActionFunc actionFunc;
    /* 0x254 */ s16 thrownTimer; // mm's s8
    /* 0x256 */ s8 hitTimer;
    /* 0x257 */ s8 objectSlot;
    /* 0x258 */ u8 flags;
    /* 0x25C */ PlayState* play;          // MM3D's: EnIshi_Init keeps play for EnIshi_SetupThrown
    /* 0x260 */ void* smallRockModel;     // MM3D's: gameplay_field_keep's small rock (model 8)
    /* 0x264 */ void* smallRockXluModel;  // MM3D's: its fading copy (model 9)
    /* 0x268 */ void* boulderModel;       // MM3D's: gameplay_field_keep's silver boulder (model 7)
    /* 0x26C */ void* ishiSmallRockModel; // MM3D's: object_ishi's small rock (model 0)
} EnIshi;                                 // size = 0x270

#ifdef __cplusplus
}
#endif

#endif
