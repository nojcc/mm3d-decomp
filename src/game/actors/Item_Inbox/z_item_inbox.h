// Unused actor that can draw a get-item model. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Item_Inbox/z_item_inbox.h, as far as the functions in this directory read it.
// MM3D's actor is 0x1F8 bytes, so actionFunc follows it (mm: 0x144).
#ifndef MM3D_Z_ITEM_INBOX_H
#define MM3D_Z_ITEM_INBOX_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ItemInbox;

typedef void (*ItemInboxActionFunc)(struct ItemInbox*, PlayState*);

typedef struct ItemInbox {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ItemInboxActionFunc actionFunc;
} ItemInbox; // size = 0x1FC

void ItemInbox_Init(Actor* thisx, PlayState* play);    // 0x40643C
void FUN_00406454(Actor* thisx, PlayState* play);      // 0x406454, mm's ItemInbox_Destroy
void FUN_00464854(Actor* thisx, PlayState* play);      // 0x464854, mm's ItemInbox_Update
void FUN_00464850(Actor* thisx, PlayState* play);      // 0x464850, mm's ItemInbox_Draw
void ItemInbox_Idle(ItemInbox* self, PlayState* play); // 0x58C048

#ifdef __cplusplus
}
#endif

#endif
