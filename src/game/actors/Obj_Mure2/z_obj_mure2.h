// The ring of bushes or rocks actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Mure2/z_obj_mure2.h and .c, the whole file.
#ifndef MM3D_Z_OBJ_MURE2_H
#define MM3D_Z_OBJ_MURE2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjMure2;

typedef void (*ObjMure2ActionFunc)(struct ObjMure2*, PlayState*);

#define OBJ_MURE2_CHILD_MAX 12
#define OBJ_MURE2_GET_CHILD_TYPE(thisx) ((thisx)->params & 3)

typedef enum ObjMure2ChildType {
    /* 0 */ OBJMURE2_CHILDTYPE_BUSH_RING,
    /* 1 */ OBJMURE2_CHILDTYPE_BUSH_SCATTERED,
    /* 2 */ OBJMURE2_CHILDTYPE_ROCK_RING,
    /* 3 */ OBJMURE2_CHILDTYPE_MAX
} ObjMure2ChildType;

typedef struct ObjMure2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjMure2ActionFunc actionFunc;
    /* 0x1FC */ Actor* actors[OBJ_MURE2_CHILD_MAX];
    /* 0x22C */ u16 spawnFlags;
    /* 0x230 */ f32 rangeMultiplier;
} ObjMure2; // size = 0x234

// MM3D's actor ids for the two children, from sActorIds (0x0068B876) in the slots where mm has ACTOR_EN_KUSA
// (0x90) and ACTOR_EN_ISHI (0xB0).
#define ACTOR_EN_KUSA 0x65
#define ACTOR_EN_ISHI 0x7C

#define OBJ_MURE2_CHILD_COUNT_BUSH_RING 9
#define OBJ_MURE2_CHILD_COUNT_BUSH_SCATTERED 12
#define OBJ_MURE2_CHILD_COUNT_ROCK_RING 8
#define OBJ_MURE2_GET_CHILD_UPPER_PARAMS(thisx) ((((thisx)->params) >> 8) & 0x1F)

typedef void (*ObjMure2SpawnPosFunc)(Vec3f[OBJ_MURE2_CHILD_MAX], ObjMure2*);

#ifdef __cplusplus
}
#endif

#endif
