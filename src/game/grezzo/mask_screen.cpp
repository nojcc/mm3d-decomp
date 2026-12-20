/* armcc 5.04 b82 matched TU. */
/* The Masks screen (an ItemScreen, include/z3Dui.h; vtable 0x639F94). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

void FUN_0059f27c(ItemScreen* self, UiScreenContext* context) {
    f32 step = context->owner->step;
    u32 i;

    FUN_005c0a7c(self, context);
    UiLayout_Calc(self->page, step);
    if (self->state != 1 && self->state != 11) {
        for (i = 0; i < 24; i++) {
            UiLayout_Calc(self->cells[i], step);
        }
    }
}

s32 FUN_0059fbec(ItemScreen* self, UiScreenContext* context) {
    return FUN_005c280c(self, context);
}

s32 FUN_0059f904(ItemScreen* self, UiScreenContext* context) {
    return FUN_005c2620(self, context) && !self->unk_CC->playing;
}

void FUN_0060a5b4(ItemScreen* self, s32 column, s32 row, f32* width, f32* height) {
    *width = (column == 6) ? 50.0f : 42.0f;
    *height = 48.0f;
}

u8 FUN_0060a5fc(ItemScreen* self, s32 column, s32 row) {
    return gCommonData.save.maskGrid[row][column];
}

UiLayout* FUN_0059f6ac(ItemScreen* self, s32 column, s32 row) {
    if (column == 6) {
        return FUN_005bfdc4(self, row);
    }
    return self->cells[row * 6 + column];
}

Vec3f* FUN_0060a5e0(MasksScreen* self, s32 column, s32 row) {
    return &self->cellPos[row][column];
}

// The masks follow the items in the item numbering.
u8 FUN_0060a61c(MasksScreen* self, s32 column, s32 row) {
    return self->vtable->getGridItem(self, column, row) + 24;
}

u8 FUN_0023d77c(ItemScreen* self, s32 slot) {
    return FUN_0023d784(slot);
}

s32 FUN_0059f410(ItemScreen* self, UiLayout* layout, s32* column, s32* row) {
    s32 i;

    for (i = 0; i < 24; i++) {
        if (self->cells[i] == layout) {
            if (column != NULL) {
                *column = i % 6;
            }
            if (row != NULL) {
                *row = i / 6;
            }
            return true;
        }
    }
    if (FUN_005c2250(self, layout, row)) {
        if (column != NULL) {
            *column = 6;
        }
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// 7 words off: the game loads the grid byte before the slot's function pointer, as a C++ virtual call evaluates its
// argument first; through ItemScreen's C vtable armcc loads the pointer first.
s32 FUN_0059f6d0(ItemScreen* self, s32 item, s32* column, s32* row) {
    s32 r;
    s32 c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 6; c++) {
            if (self->vtable->getSlotItem(self, gCommonData.save.maskGrid[r][c]) == item) {
                *column = c;
                *row = r;
                return true;
            }
        }
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// 12 words off, as the Items screen's FUN_0059ed58: the game loads the context's screen before the getter's guard and
// compares it first (cmp r4, r0).
void FUN_0059ff7c(ItemScreen* self, UiScreenContext* context) {
    FUN_005c2858(self, context);
    FUN_005c2248(self, context->activeScreen != UiScreenMgr::Get().GetScreen(UI_SCREEN_ITEMS));
}
#endif
