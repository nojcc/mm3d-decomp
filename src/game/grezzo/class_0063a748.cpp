/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A748 (include/grezzo/class_0063a748.h), a screen. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a748.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063c228.h"

void Unk63A748::vfunc_08() {
    touchBackground = UiCommonLayouts::Get().GetLayout(3);
    unk_10C = 0;
    unk_10D = true;
}

#ifdef NON_MATCHING
// armcc unrolls the 8-widget loop; the game keeps it a loop.
void Unk63A748::vfunc_28(UiScreenContext* context) {
    u32 i;

    D_00656010 = 0;
    UiAnimPlayer_Play(unk_30, unk_38, 0, 0.0f);
    for (i = 0; i < 8; i++) {
        UiWidget_Hide(&widgets[i]->place);
    }
    if (unk_10D) {
        Audio_PlaySfx(0x100076D);
    }
}
#endif

void Unk63A748::DrawCursor() {
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), touchBackground, LAYOUT_DRAW_QUEUE_TOUCH_BACK, 0);
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_08, LAYOUT_DRAW_QUEUE_TOUCH_5, 1);
}

void Unk63A748::FUN_005be7ec(f32 step) {
    s32 frame;

    UiLayout_Calc(touchBackground, step);
    UiLayout_Calc(unk_08, step);
    if (mask != 0) {
        if (--timer == 0) {
            frame = unk_4C->frame;
            do {
                frame++;
                if (mask & (1 << frame)) {
                    break;
                }
                if (frame >= 4) {
                    frame = -1;
                }
            } while (mask != 0);
            UiAnimPlayer_SetFrame(unk_4C, frame);
            timer = 30;
        }
    }
}

void Unk63A748::vfunc_30(UiScreenContext* context) {
    LayoutManager::Get().Destroy(unk_08);
    unk_08 = NULL;
}
