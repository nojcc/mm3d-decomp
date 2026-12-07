// The water a bottle pours out. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Aqua/z_obj_aqua.h, as far as it is used.
#ifndef MM3D_Z_OBJ_AQUA_H
#define MM3D_Z_OBJ_AQUA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjAqua;

typedef void (*ObjAquaActionFunc)(struct ObjAqua*, PlayState*);

// MM3D tests two bits where mm tests one.
#define AQUA_GET_TYPE(thisx) ((thisx)->params & 3)
#define AQUA_TYPE_HOT 1

typedef struct ObjAqua {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x58];
    /* 0x250 */ ObjAquaActionFunc actionFunc;
    /* 0x254 */ s16 counter;
    /* 0x256 */ u8 alpha;
    /* 0x258 */ s16 unk_198; // mm's name, after its offset there
} ObjAqua;

void func_80ACBDFC(ObjAqua* self, PlayState* play); // 0x2CF850
void FUN_00381e14(ObjAqua* self, PlayState* play);  // 0x381E14

#ifdef __cplusplus
}
#endif

#endif
