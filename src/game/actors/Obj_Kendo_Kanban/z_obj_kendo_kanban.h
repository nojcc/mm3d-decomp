// The swordsman school's practice board. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Kendo_Kanban/z_obj_kendo_kanban.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_KENDO_KANBAN_H
#define MM3D_Z_OBJ_KENDO_KANBAN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjKendoKanban;

typedef void (*ObjKendoKanbanActionFunc)(struct ObjKendoKanban*, PlayState*);

typedef struct ObjKendoKanban {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder colliderCylinder;
    /* 0x250 */ ColliderTris colliderTris;
    /* 0x270 */ char unk_270[0xB8];
    /* 0x328 */ ObjKendoKanbanActionFunc actionFunc;
    /* 0x32C */ Vec3f cornerPos[4];
} ObjKendoKanban;

#define OBJKENDOKANBAN_DIR_DOWN -1
#define OBJKENDOKANBAN_DIR_UNDETERMINED 0
#define OBJKENDOKANBAN_DIR_UP 1

void ObjKendoKanban_SetupTumble(ObjKendoKanban* self, PlayState* play); // 0x4E5B30
void ObjKendoKanban_DoNothing(ObjKendoKanban* self, PlayState* play);   // 0x46641C
void ObjKendoKanban_Tumble(ObjKendoKanban* self, PlayState* play);      // 0x487F90
void ObjKendoKanban_Settled(ObjKendoKanban* self, PlayState* play);     // 0x488348

#ifdef __cplusplus
}
#endif

#endif
