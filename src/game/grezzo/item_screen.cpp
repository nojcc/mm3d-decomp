/* armcc 5.04 b82 matched TU. */
/* The Items screen (ItemScreen, include/z3Dui.h; vtable 0x639EE4). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

void FUN_0059e17c(ItemScreen* self, UiScreenContext* context) {
    f32 step;
    u32 i;

    FUN_005c0a7c(self, context);
    step = context->owner->step;
    UiLayout_Calc(self->page, step);
    if (self->state != 1 && self->state != 11) {
        for (i = 0; i < 20; i++) {
            UiLayout_Calc(self->cells[i], step);
        }
    }
}

s32 FUN_0059e704(ItemScreen* self, UiScreenContext* context) {
    return FUN_005c2620(self, context) && !self->unk_CC->playing;
}

#ifdef NON_MATCHING
// Both: the game loads the context's screen before the getter's guard and compares it first (cmp r4, r0). An inline
// helper taking the screen as its argument loads it first too, but armcc still compares the gUiScreens entry first,
// whichever side of == it is written on.
void FUN_0059ed58(ItemScreen* self, UiScreenContext* context) {
    FUN_005c2858(self, context);
    FUN_005c2248(self, context->activeScreen != UiScreenMgr::Get().GetScreen(UI_SCREEN_MASKS));
}

void FUN_0059edd8(ItemScreen* self, UiScreenContext* context) {
    FUN_005c2944(self, context);
    if (context->nextScreen == UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN)) {
        UiAnimPlayer_Play(self->unk_CC, self->unk_C8, 0, 0.0f);
    }
}
#endif

void FUN_0060a548(ItemScreen* self, s32 column, s32 row, f32* width, f32* height) {
    *width = (column == 5) ? 50.0f : 48.0f;
    *height = 48.0f;
}

u8 FUN_0060a588(ItemScreen* self, s32 column, s32 row) {
    return gCommonData.save.itemGrid[row][column];
}

Vec3f* FUN_0060a570(ItemsScreen* self, s32 column, s32 row) {
    return &self->cellPos[row][column];
}

u8 FUN_0060a5a8(ItemsScreen* self, s32 column, s32 row) {
    return self->vtable->getGridItem(self, column, row);
}

u8 FUN_00200e48(ItemScreen* self, s32 slot) {
    return Inventory_GetSlotItem(slot);
}

s32 FUN_0059e30c(ItemScreen* self, UiLayout* layout, s32* column, s32* row) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->cells[i] == layout) {
            if (column != NULL) {
                *column = i % 5;
            }
            if (row != NULL) {
                *row = i / 5;
            }
            return true;
        }
    }
    if (FUN_005c2250(self, layout, row)) {
        if (column != NULL) {
            *column = 5;
        }
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// 7 words off: the game loads the grid byte before the slot's function pointer, as a C++ virtual call evaluates its
// argument first; through ItemScreen's C vtable armcc loads the pointer first.
s32 FUN_0059e4d4(ItemScreen* self, s32 item, s32* column, s32* row) {
    s32 r;
    s32 c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 5; c++) {
            if (self->vtable->getSlotItem(self, gCommonData.save.itemGrid[r][c]) == item) {
                *column = c;
                *row = r;
                return true;
            }
        }
    }
    return false;
}
#endif
