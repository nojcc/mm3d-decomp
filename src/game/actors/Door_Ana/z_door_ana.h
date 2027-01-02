// The grotto hole actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Door_Ana/z_door_ana.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DOOR_ANA_H
#define MM3D_Z_DOOR_ANA_H

#include "global.h"
#include "unk_005ef2a4.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DoorAna;

typedef void (*DoorAnaActionFunc)(struct DoorAna*, PlayState*);

typedef struct DoorAna {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder bombCollider;
    /* 0x250 */ DoorAnaActionFunc actionFunc;
    /* 0x254 */ void* model;
    /* 0x258 */ Unk5EF2A4 unk_258; // what FUN_005ef200 loads and FUN_005ef2bc frees
} DoorAna;

#define DOORANA_TYPE_BITMASK 0x300
#define DOORANA_TYPE_VISIBLE 0x000
#define DOORANA_TYPE_HIDDEN_STORMS 0x100 // Incomplete, leftover from OoT
#define DOORANA_TYPE_HIDDEN_BOMB 0x200
#define DOORANA_TYPE_VISIBLE_SCENE_EXIT 0x300 // Destination dependent on scene exit list

#define DOORANA_GET_ITEMFLAGS(thisx) ((thisx)->params & 0xFF)
#define DOORANA_GET_EXIT_INDEX(thisx) ((thisx)->params & 0x1F)
#define DOORANA_GET_ENTRANCE(thisx) ((((thisx)->params >> 12) & 0x7) - 1)
#define DOORANA_GET_EX_ENTRANCE(thisx) ((thisx)->home.rot.z + 1)

extern ColliderCylinderInit sDoorAnaCylinderInit; // 0x0066A83C, mm's sCylinderInit

extern u16 sDoorAnaEntrances[]; // 0x0066A874, mm's sEntrances

#define DOORANA_GET_TYPE(thisx) ((thisx)->params & DOORANA_TYPE_BITMASK)
#define DOORANA_SET_TYPE(thisx, t) ((thisx)->params = ((thisx)->params & ~DOORANA_TYPE_BITMASK) + (t))

void DoorAna_WaitClosed(DoorAna* self, PlayState* play); // 0x2CC1EC
void DoorAna_WaitOpen(DoorAna* self, PlayState* play);   // 0x58A998
void DoorAna_GrabLink(DoorAna* self, PlayState* play);   // 0x30E62C

#ifdef __cplusplus
}
#endif

#endif
