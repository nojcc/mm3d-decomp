/* armcc 5.04 b82 matched TU. */
/* Joker.Main.ItemIcon's setters and ItemIcon_FrameOf (docs/ui.md). UiWidget_SetVisible (0x1E11AC, out of line
 * elsewhere) is inlined here as a static copy: it stores the flags before it clears the visible change in activeFlags.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder.
 */
#include "global.h"

extern "C" {

static void UiWidget_SetVisible(UiWidgetPlace* place, s32 visible) {
    if ((place->flags & UI_WIDGET_VISIBLE) != visible) {
        place->flags = (place->flags & ~UI_WIDGET_VISIBLE) | visible | UI_WIDGET_VISIBLE_CHANGED;
        place->activeFlags &= ~UI_WIDGET_VISIBLE_CHANGED;
        if (visible) {
            place->activeFlags |= UI_WIDGET_VISIBLE_CHANGED;
        }
    }
}

void ItemIcon_SetFrame(ItemIcon* self, s32 frame) {
    UiWidgetPlace* place = &self->layout.root.place;

    if (frame != ITEM_ICON_NONE) {
        UiAnimPlayer_SetFrame(self->framePlayer, frame);
        UiWidget_SetVisible(place, true);
    } else {
        UiWidget_SetVisible(place, false);
    }
    self->frame = frame;
}

u32 ItemIcon_FrameOf(u32 item) {
    if (item != ITEM_ICON_NONE) {
        return sItemIconFrames[item];
    }
    return item;
}

#ifdef NON_MATCHING
// 4 words off: the game copies show into a second register with movs and ORs it in after the flags; armcc tests it
// with cmp and ORs it first. UiWidget_SetVisible's own body (0x1E11AC) differs the same way.
void ItemIcon_ShowCount(ItemIcon* self, s32 show) {
    UiWidget_SetVisible(&self->count->place, show);
}
#endif
}
