/* armcc 5.04 b82 matched TU. */
/* FUN_001d746c (0x1D746C): shows the item's icon, or hides it for an item without one. Written from the game's code. */
#include "global.h"

extern "C" {

static u32 FrameOf(u32 item) {
    if (item != ITEM_ICON_NONE) {
        return sItemIconFrames[item];
    }
    return item;
}

static void SetFrame(void* arg0, s32 frame) {
    ItemIcon* self = (ItemIcon*)arg0;
    UiWidgetPlace* place = &self->layout.root.place;

    if (frame != ITEM_ICON_NONE) {
        UiAnimPlayer_SetFrame(self->framePlayer, frame);
        UiWidgetPlace_SetVisible(place, true);
    } else {
        UiWidgetPlace_SetVisible(place, false);
    }
    self->frame = frame;
}

void FUN_001d746c(ItemIcon* self, s32 item) {
    SetFrame(self, (item == ITEM_ICON_NONE) ? ITEM_ICON_NONE : sItemIconFrames[item]);
}
}
