/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A5D0 (include/grezzo/class_0063a5d0.h), a screen. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. FUN_005bc0fc (0x5BC0FC) finds a layout
 * among its cells; the slots of its second vtable call it, the third through 0x5BBE34 (0x5BBE5C). */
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

#ifdef NON_MATCHING
// 4 words off: the held button and arg3 have each other's register (0x6150D8, 0x6150E4). It matches with the tests in
// an inline function that nothing shows the game has, which is steering (CONTRIBUTING section 6).
bool Unk63A5D0::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    // Read before the cells are searched (0x6150E4).
    UiStateLayout* held = GetHeldButton();

    if (!FUN_005bc0fc(this, button, NULL, NULL) && arg3 && held == button) {
        button->SetState(2);
        return true;
    }
    return false;
}
#endif

extern "C" {

s32 FUN_005bc0fc(Unk63A5D0* self, UiLayout* layout, s32* column, s32* row) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->unk_5C[i] == layout) {
            if (column != NULL) {
                *column = i % 5;
            }
            if (row != NULL) {
                *row = i / 5;
            }
            return true;
        }
    }
    for (i = 0; i < 4; i++) {
        if (self->unk_4C[i] == layout) {
            if (column != NULL) {
                *column = 5;
            }
            if (row != NULL) {
                *row = i;
            }
            return true;
        }
    }
    return false;
}
}
