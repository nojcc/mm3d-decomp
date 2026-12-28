/* armcc 5.04 b82 matched TU. */
/* Joker.Main.ItemIcon's setters and ItemIcon_FrameOf (docs/ui.md). Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

extern "C" {

void ItemIcon_SetCountColor(ItemIcon* self, u8 color) {
    UiAnimPlayer_SetFrame(self->colorPlayer, color);
}

void ItemIcon_SetFrame(ItemIcon* self, s32 frame) {
    UiWidgetPlace* place = &self->layout.root.place; // what both branches show or hide

    if (frame != ITEM_ICON_NONE) {
        UiAnimPlayer_SetFrame(self->framePlayer, frame);
        UiWidgetPlace_SetVisible(place, true);
    } else {
        UiWidgetPlace_SetVisible(place, false);
    }
    self->frame = frame;
}

u32 ItemIcon_FrameOf(u32 item) {
    if (item != ITEM_ICON_NONE) {
        return sItemIconFrames[item];
    }
    return item;
}

// Shows or hides the count.
void FUN_00601bf0(ItemIcon* self, bool show) {
    UiWidgetPlace_SetVisible(&self->count->place, show);
}

void ItemIcon_SetCount(ItemIcon* self, s32 count) {
    UiWidgetPlace* place = &self->tens->place;
    s32 tens;

    UiWidgetPlace_SetVisible(place, count > 9);
    tens = count / 10;
    UiAnimPlayer_SetFrame(self->tensPlayer, tens);
    UiAnimPlayer_SetFrame(self->onesPlayer, count % 10);
    self->number = count;
}
}
