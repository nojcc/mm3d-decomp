// The grotto hole actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Door_Ana/z_door_ana.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DOOR_ANA_H
#define MM3D_Z_DOOR_ANA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DoorAna;

typedef void (*DoorAnaActionFunc)(struct DoorAna*, PlayState*);

typedef struct DoorAna {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder bombCollider;
    /* 0x250 */ DoorAnaActionFunc actionFunc;
} DoorAna;

#define DOORANA_TYPE_BITMASK 0x300
#define DOORANA_TYPE_VISIBLE 0x000
#define DOORANA_TYPE_HIDDEN_STORMS 0x100 // Incomplete, leftover from OoT
#define DOORANA_TYPE_HIDDEN_BOMB 0x200
#define DOORANA_TYPE_VISIBLE_SCENE_EXIT 0x300 // Destination dependent on scene exit list

#define DOORANA_GET_TYPE(thisx) ((thisx)->params & DOORANA_TYPE_BITMASK)
#define DOORANA_SET_TYPE(thisx, t) ((thisx)->params = ((thisx)->params & ~DOORANA_TYPE_BITMASK) + (t))

void DoorAna_WaitClosed(DoorAna* self, PlayState* play); // 0x2CC1EC
void DoorAna_WaitOpen(DoorAna* self, PlayState* play);   // 0x58A998

#ifdef __cplusplus
}
#endif

#endif
