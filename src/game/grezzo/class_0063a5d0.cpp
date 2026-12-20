/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A5D0 (include/grezzo/class_0063a5d0.h), a screen. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a5d0.h"

void Unk63A5D0::vfunc_08() {
    Unk63A8AC::vfunc_08();
}

void Unk63A5D0::vfunc_10() {
    Unk63A8AC::vfunc_10();
}

int Unk63A5D0::vfunc_18(UiScreenContext* context) {
    return Unk63A8AC::vfunc_18(context);
}

void Unk63A5D0::vfunc_38(UiScreenContext* context) {
    Unk63A8AC::vfunc_38(context);
    if (unk_28 != NULL) {
        UiLayout_Calc(unk_28, 1.0f / 30.0f);
    }
}

void Unk63A5D0::DrawCursor() {
    u32 i;

    Unk63A8AC::DrawCursor();
    if (unk_28 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_28, LAYOUT_DRAW_QUEUE_TOUCH_5, 1);
    }
    for (i = 0; i < ARRAY_COUNT(unk_5C); i++) {
        UiLayout* layout = unk_5C[i];

        if (layout != NULL) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), layout, LAYOUT_DRAW_QUEUE_TOUCH_5, 2);
        }
    }
}

void Unk63A5D0::vfunc_30(UiScreenContext* context) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (unk_28 != NULL) {
        layoutMgr.Destroy(unk_28);
        unk_28 = NULL;
    }
    Unk63A8AC::vfunc_30(context);
}

int Unk63A5D0::vfunc_2C(UiScreenContext* context) {
    vfunc_38(context);
    if (!Unk63A8AC::vfunc_2C(context)) {
        return false;
    }
    return !unk_34->playing;
}

void Unk63A5D0::vfunc_28(UiScreenContext* context) {
    Unk63A8AC::vfunc_28(context);
    vfunc_44();
    UiAnimPlayer_Play(unk_34, unk_30, 0, 0.0f);
    if (unk_40->anim != unk_3C) {
        UiAnimPlayer_Play(unk_40, unk_3C, 0, 0.0f);
    }
}

Vec3f* Unk63A5D0::vfunc_4C(s32 column, s32 row) {
    return &cellPositions[row][column];
}
