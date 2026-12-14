// The Music Box House's closet doors. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Hgdoor/z_obj_hgdoor.h, as far as the functions in this directory read it; its fields at
// MM3D's offsets.
#ifndef MM3D_Z_OBJ_HGDOOR_H
#define MM3D_Z_OBJ_HGDOOR_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjHgdoor;

typedef void (*ObjHgdoorActionFunc)(struct ObjHgdoor*, PlayState*);

#define OBJHGDOOR_IS_RIGHT_DOOR(thisx) ((thisx)->params & 0x8000)
#define ACTOR_EN_HG 0x1DF // MM3D's id for the N64 game's ACTOR_EN_HG (0x250)

typedef struct ObjHgdoor {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjHgdoorActionFunc actionFunc;
    /* 0x210 */ s16 csId;
    /* 0x212 */ s16 rotation;
    /* 0x214 */ s16 timer;
    /* 0x216 */ u16 cueId;
} ObjHgdoor;

void ObjHgdoor_StopCs(ObjHgdoor* self, PlayState* play); // 0x4098E0

#ifdef __cplusplus
}
#endif

#endif
