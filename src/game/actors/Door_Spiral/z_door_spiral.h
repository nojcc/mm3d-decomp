// A spiral staircase. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Door_Spiral/z_door_spiral.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DOOR_SPIRAL_H
#define MM3D_Z_DOOR_SPIRAL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DoorSpiral;

typedef void (*DoorSpiralActionFunc)(struct DoorSpiral*, PlayState*);

#define DOORSPIRAL_GET_TYPE(thisx) (((thisx)->params >> 8) & 0x3)
#define DOORSPIRAL_GET_DIRECTION(thisx) (((thisx)->params >> 7) & 0x1)

typedef struct DoorSpiral {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 shouldClimb;
    /* 0x1F9 */ u8 type;
    /* 0x1FA */ u8 direction;
    /* 0x1FB */ u8 unk147;
    /* 0x1FC */ u8 unk148;
    /* 0x1FD */ s8 objectSlot;
    /* 0x1FE */ s16 unk14A;
    /* 0x200 */ DoorSpiralActionFunc actionFunc;
    /* 0x204 */ void* models[2]; // MM3D's: FUN_0041f4f4 frees them
} DoorSpiral;

// mm's SpiralInfo; MM3D's entry is 6 bytes, with unk_0B and unk_0C at 0x4 and 0x5.
typedef struct SpiralInfo {
    /* 0x0 */ s8 cmbIndex[2]; // MM3D's: the object's two CMBs (mm's dLists)
    /* 0x2 */ char unk_02[0x2];
    /* 0x4 */ u8 unk_0B;
    /* 0x5 */ u8 unk_0C;
} SpiralInfo; // size = 0x6

extern SpiralInfo sSpiralInfoTable[]; // 0x0066A9F8

s32 FUN_00318318(DoorSpiral* self, PlayState* play);   // 0x318318: where mm calls func_809A2B70
void DoorSpiral_Init(Actor* thisx, PlayState* play);   // 0x41F3A4
void func_809A2DB0(DoorSpiral* self, PlayState* play); // 0x2CE3D8
void func_809A2FF8(DoorSpiral* self, PlayState* play); // 0x58C2FC
void func_809A3098(DoorSpiral* self, PlayState* play); // 0x57D20C

// The room test falls through into the body and branches to Actor_Kill at the end. The game branches over a
// tail call to Actor_Kill. Reversing the comparison does not change that.
static inline void DoorSpiral_SetupAction(DoorSpiral* self, DoorSpiralActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

#ifdef __cplusplus
}
#endif

#endif
