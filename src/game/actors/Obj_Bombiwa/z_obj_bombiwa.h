// The bombable boulder. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Bombiwa/z_obj_bombiwa.h, as far as it is used.
#ifndef MM3D_Z_OBJ_BOMBIWA_H
#define MM3D_Z_OBJ_BOMBIWA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjBombiwa;

typedef void (*ObjBombiwaActionFunc)(struct ObjBombiwa*, PlayState*);

#define OBJBOMBIWA_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define OBJBOMBIWA_GET_100(thisx) (((thisx)->params >> 8) & 1)
#define OBJBOMBIWA_GET_8000(thisx) (((thisx)->params >> 0xF) & 1)

#define OBJBOMBIWA_100_0 0

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ Vec3f unk_04;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ Vec3s unk_14;
    /* 0x1A */ s16 unk_1A;
} ObjBombiwaStruct; // size = 0x1C

typedef struct ObjBombiwa {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ ObjBombiwaStruct unk_190[4]; // mm's names, after their offsets there
    /* 0x2C0 */ s8 unk_200;
    /* 0x2C1 */ s8 unk_201;
    /* 0x2C2 */ s8 unk_202;
    /* 0x2C3 */ u8 unk_203;
    /* 0x2C4 */ ObjBombiwaActionFunc actionFunc;
    // MM3D's: the models func_003B9C2C makes in Init, the first for the small boulder (OBJBOMBIWA_100_0), the others
    // for the large one.
    /* 0x2C8 */ void* model;
    /* 0x2CC */ void* largeModels[2];
    /* 0x2D4 */ void* fragmentModels[4];
} ObjBombiwa; // size = 0x2E4

void ObjBombiwa_Init(Actor* thisx, PlayState* play);   // 0x4369B4
s32 func_809393B0(Actor* thisx);                       // 0x3DD99C
s32 func_80939470(Actor* thisx);                       // 0x40DFB4
void func_80939EF4(ObjBombiwa* self, PlayState* play); // 0x58100C
void func_8093A1F0(ObjBombiwa* self, PlayState* play); // 0x256E58
void func_8093A418(Actor* thisx, PlayState* play);     // 0x4873C4, the small boulder's draw
void func_8093A608(Actor* thisx, PlayState* play);     // 0x4A812C, the large boulder's draw
void FUN_00487518(Actor* thisx, PlayState* play);      // 0x487518, mm's ObjBombiwa_Update

#ifdef __cplusplus
}
#endif

#endif
