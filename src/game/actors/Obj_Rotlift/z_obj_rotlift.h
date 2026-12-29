// The rotating platforms with Deku Flowers in Woodfall Temple. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Rotlift/z_obj_rotlift.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_ROTLIFT_H
#define MM3D_Z_OBJ_ROTLIFT_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJROTLIFT_GET_TYPE(thisx) ((thisx)->params & 1)

typedef enum ObjRotliftType {
    /* 0 */ OBJROTLIFT_TYPE_PLATFORMS,
    /* 1 */ OBJROTLIFT_TYPE_SPIKES
} ObjRotliftType;

typedef struct ObjRotlift {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ DynaPolyActor* dekuFlowers[2]; // ObjEtcetera
    /* 0x214 */ void* model;                   // MM3D's
} ObjRotlift;

#define OBJROTLIFT_FIRST_DEKU_FLOWER_IS_GOLD(thisx) ((thisx)->params & 0x4000)
#define DEKU_FLOWER_TYPE_GOLD 2

typedef struct ObjRotliftModelInfo {
    /* 0x0 */ s32 modelIndex;
    /* 0x4 */ s32 colHeaderIndex;
} ObjRotliftModelInfo;

static inline void ObjRotlift_MoveDekuFlowers(ObjRotlift* self) {
    DynaPolyActor** dekuFlower = self->dekuFlowers;
    DynaPolyActor* curDekuFlower;
    f32 posOffset = 300.0f;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->dekuFlowers); i++, dekuFlower++) {
        curDekuFlower = *dekuFlower;

        if (curDekuFlower->actor.update == NULL) {
            *dekuFlower = NULL;
        } else {
            curDekuFlower->actor.world.pos.x =
                self->dyna.actor.world.pos.x + posOffset * Math_SinS(self->dyna.actor.shape.rot.y);
            curDekuFlower->actor.world.pos.y = self->dyna.actor.world.pos.y + 380.0f * self->dyna.actor.scale.y;
            curDekuFlower->actor.world.pos.z =
                self->dyna.actor.world.pos.z + posOffset * Math_CosS(self->dyna.actor.shape.rot.y);
            curDekuFlower->actor.shape.rot.y = self->dyna.actor.shape.rot.y;
        }

        posOffset -= 600.0f;
    }
}

#ifdef __cplusplus
}
#endif

#endif
