// The great fairy's mask or sword, shown in a cutscene. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Demo_Getitem/z_demo_getitem.h.
#ifndef MM3D_Z_DEMO_GETITEM_H
#define MM3D_Z_DEMO_GETITEM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DemoGetitem;

typedef void (*DemoGetitemActionFunc)(struct DemoGetitem*, PlayState*);

#define DEMOGETITEM_GET_F(thisx) ((thisx)->params & 0xF)

typedef enum {
    /* 0 */ DEMOGETITEM_ITEM_MASK_GREAT_FAIRY,
    /* 1 */ DEMOGETITEM_ITEM_SWORD_GREAT_FAIRY
} DemoGetitemItemIndex;

typedef struct DemoGetitem {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u16 getItemDrawId;
    /* 0x1FA */ u16 cueType;
    /* 0x1FC */ u8 objectSlot;
    /* 0x1FD */ char unk_1FD[0x3];
    /* 0x200 */ DemoGetitemActionFunc actionFunc;
    /* 0x204 */ void* model; // MM3D's
} DemoGetitem;               // size = 0x208

extern s16 sDemoGetitemObjectIds[]; // 0x668938
extern u16 sDemoGetitemDrawIds[];   // 0x66893C
extern u16 sDemoGetitemCueTypes[];  // 0x668940

void DemoGetitem_Wait(DemoGetitem* self, PlayState* play);                   // 0x25F178
void DemoGetitem_Init(Actor* thisx, PlayState* play);                        // 0x450184
void DemoGetitem_Draw(Actor* thisx, PlayState* play);                        // 0x498E70
void DemoGetitem_PerformCutsceneActions(DemoGetitem* self, PlayState* play); // 0x58CCEC
void FUN_00450224(Actor* thisx, PlayState* play);                            // 0x450224, mm's DemoGetitem_Destroy

#ifdef __cplusplus
}
#endif

#endif
