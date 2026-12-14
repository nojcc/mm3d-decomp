/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Item_Inbox/z_item_inbox.c.
 * `this` is `self`. The actor is 0x1F8 bytes, so actionFunc is at 0x1F8 (mm: 0x144) and the instance is 0x1FC.
 * ItemInbox_Draw is empty: mm sets up two lights and calls GetItem_Draw.
 * FUN_00406454, FUN_00464854 and FUN_00464850 are mm's ItemInbox_Destroy, ItemInbox_Update and ItemInbox_Draw.
 * An empty function and the actionFunc tail call are each shared with many actors, so those three stay FUN_.
 * ItemInbox_Idle is the same bytes as FUN_0025ad58 (mm's func_809200F8); ItemInbox_Init's pool holds its address
 * and the scale 0.2f, which is what names it. */
#include "game/actors/Item_Inbox/z_item_inbox.h"

extern "C" {

void ItemInbox_Init(Actor* thisx, PlayState* play) {
    ItemInbox* self = (ItemInbox*)thisx;

    self->actionFunc = ItemInbox_Idle;
    Actor_SetScale(&self->actor, 0.2f);
}

void FUN_00406454(Actor* thisx, PlayState* play) {
}

void ItemInbox_Idle(ItemInbox* self, PlayState* play) {
    if (Flags_GetTreasure(play, (self->actor.params >> 8) & 0x1F)) {
        Actor_Kill(&self->actor);
    }
}

void FUN_00464854(Actor* thisx, PlayState* play) {
    ItemInbox* self = (ItemInbox*)thisx;

    self->actionFunc(self, play);
}

void FUN_00464850(Actor* thisx, PlayState* play) {
}
}
