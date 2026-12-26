/* armcc 5.04 b82 matched TU. */
/* The Masks screen (an ItemScreen, include/z3Dui.h; vtable 0x639F94). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063c814.h"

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

void FUN_0059ff7c(ItemScreen* self, UiScreenContext* context) {
    FUN_005c2858(self, context);
    FUN_005c2248(self, !UiScreenMgr::IsSame(context->activeScreen, UiScreenMgr::Get().GetScreen(UI_SCREEN_ITEMS)));
}

void FUN_0059fffc(ItemScreen* self, UiScreenContext* context) {
    FUN_005c2944(self, context);
    if (UiScreenMgr::IsSame(context->nextScreen, UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN))) {
        UiAnimPlayer_Play(self->unk_CC, self->unk_C8, 0, 0.0f);
    }
}

// Slot 26: puts the cells, or in state 1 the slots, at their places in the page as the state changes from last.
void FUN_0059f184(MasksScreen* self, UiScreenContext* context, u32 state, u32 last, s32 arg4) {
    u32 i;

    FUN_005c0620((ItemScreen*)self, context, state, last, arg4);
    switch (last) {
        case 1:
        case 11:
            for (i = 0; i < 24; i++) {
                UiWidget_SetLayout(self->spots[i], self->cells[i]);
            }
            break;
        case 10:
            ((ItemScreen*)self)->unk_BC = 1;
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
    }
    switch (state) {
        case 1:
            for (i = 0; i < 24; i++) {
                UiWidget_SetLayout(self->spots[i], self->slots[i]);
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            FUN_005a008c((ItemScreen*)self);
            break;
        case 9:
            break;
        default:
            return;
    }
    FUN_0059f49c((ItemScreen*)self);
}

void MaskScreen_Draw(ItemScreen* self, UiScreenContext* context) {
    u32 i;

    ItemScreen_DrawBase(self, context);
    LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->page, 5, 1);
    if (self->state != 1 && self->state != 11) {
        for (i = 0; i < 24; i++) {
            UiLayout* cell = self->cells[i];
            ItemIcon* icon = ((ItemIconButton*)cell)->icon;

            if (self->held[0] != (UiLayout*)icon && self->held[1] != (UiLayout*)icon) {
                s32 order;

                if (cell == D_00656010) {
                    order = 7;
                } else if ((UiLayout*)self->vtable->getCell(self, self->cursorColumn, self->cursorRow) == cell) {
                    order = 4;
                } else if (FUN_0060a640(self) &&
                           (UiLayout*)self->vtable->getCell(self, self->unk_1A, self->unk_1B) == cell) {
                    order = 3;
                } else {
                    order = 2;
                }
                LayoutDrawManager_Draw(LayoutDrawManager_Get(), cell, 5, order);
            }
        }
    }
}
