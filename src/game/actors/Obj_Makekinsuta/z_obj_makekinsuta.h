// The spawner of a Gold Skulltula's soft soil. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Makekinsuta/z_obj_makekinsuta.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_OBJ_MAKEKINSUTA_H
#define MM3D_Z_OBJ_MAKEKINSUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJMAKEKINSUTA_GET_1F(thisx) (((thisx)->params >> 8) & 0x1F)
#define OBJMAKEKINSUTA_GETS_3(params) ((params & 3) & 0xFF)
#define OBJMAKEKINSUTA_GETS_FC(params) (((params & 0xFC) >> 2) & 0xFF)
#define OBJMAKEKINSUTA_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)

typedef struct ObjMakekinsuta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s8 unk144;
} ObjMakekinsuta; // size = 0x1FC

void func_8099FD7C(Actor* thisx, PlayState* play);          // 0x4EC940
void ObjMakekinsuta_Update(Actor* thisx, PlayState* play);  // 0x4EC8A4
void ObjMakekinsuta_Destroy(Actor* thisx, PlayState* play); // 0x4BF14C

#ifdef __cplusplus
}
#endif

#endif
