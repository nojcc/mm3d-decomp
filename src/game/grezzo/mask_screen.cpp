/* armcc 5.04 b82 matched TU. */
/* The Masks screen (an ItemScreen, include/z3Dui.h; vtable 0x639F94). No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a7fc.h"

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
    return ((ItemScreen*)self)->vtable->getGridItem(self, column, row) + 24;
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

s32 FUN_0059f6d0(ItemScreen* self, s32 item, s32* column, s32* row) {
    s32 r;
    s32 c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 6; c++) {
            s32 slot = gCommonData.save.maskGrid[r][c]; // the grid holds slots, not masks

            if (self->vtable->getSlotItem(self, slot) == item) {
                *column = c;
                *row = r;
                return true;
            }
        }
    }
    return false;
}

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

// Whether the mask in a slot (from 0) has not been given away on the moon.
static inline bool HasMask(s32 slot) {
    u16 given = D_006568D8[slot];

    return (gCommonData.masksGivenOnMoon[given >> 8] & given) == 0;
}

// Puts each item button's icon at its mask's cell, for the masks.
void FUN_0059f49c(ItemScreen* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 c = 0;
        s32 r = 0;
        bool found = false;
        s32 item = GET_CUR_FORM_BTN_ITEM(i + 1);

        if (item >= ITEM_MASK_DEKU && item <= ITEM_MASK_DEKU + 23) {
            s32 slot = (u8)(GET_CUR_FORM_BTN_SLOT(i + 1) - 24);

            for (r = 0; r < 4; r++) {
                for (c = 0; c < 6; c++) {
                    if (gCommonData.save.maskGrid[r][c] == slot) {
                        found = HasMask(slot);
                        goto end;
                    }
                }
            }
        }
    end:
        FUN_005c1ea4(self, i, found, &((MasksScreen*)self)->cellPos[r][c]);
    }
}

#ifdef NON_MATCHING
// About 106 words off. It matches with the layouts, listeners and positions read and set through helpers that nothing
// shows the game has, which is steering (CONTRIBUTING section 6).
void MasksScreen::InitLayouts(UiScreenContext* context) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    page = layoutMgr.CreateByName("Joker.Main.Play.SubMenu.MenuMask");
    if (page != NULL) {
        UiLayout_Calc(page, 1.0f / 30.0f);
        unk_CC = (UiAnimPlayer*)UiLayout_FindPlayer(page, "leftPaneTransition");
        unk_C4 = UiLayout_FindAnim(page, "in_menu_mask_anim");
        unk_C8 = UiLayout_FindAnim(page, "out_menu_mask_anim");
        FUN_005c0f74((ItemScreen*)this, page, this);
    }
    FindSpots();
    for (s32 i = 0; i < 24; i++) {
        slots[i] = spots[i]->layout;
    }

    u16 id = layoutMgr.FindId("Joker.Main.Play.ItemIconButton");

    for (u32 i = 0; i < 24; i++) {
        cells[i] = layoutMgr.Create(id, LAYOUT_CREATE_FLAGS);
        ((ItemIconButton*)cells[i])->listener = this;
        cellPos[(s32)i / 6][(s32)i % 6] = ((PlaceElement*)spots[i]->element)->pos;
    }
    unk_BC = 0;
    FUN_005a008c((ItemScreen*)this);
    FUN_005c2674((ItemScreen*)this, context);
    if (GetUnk9D()) {
        UiAnimPlayer_Play(unk_CC, unk_C4, 0, 0.0f);
        FUN_005bfd68((ItemScreen*)this, context, 1, 0);
    } else {
        FUN_00191e88(unk_CC, unk_C8, 0.0f);
        FUN_0059f49c((ItemScreen*)this);
        FUN_005bfd68((ItemScreen*)this, context, 2, 0);
    }
}
#endif

#ifdef NON_MATCHING
// About 19 words off. It matches with the call in a helper that reads the touch position through two getters. Nothing
// shows the game has them, so that is steering (CONTRIBUTING section 6).
void FUN_0059f2dc(ItemScreen* self, UiScreenContext* context, const TouchInput* touch, f32 step) {
    if (self->page != NULL) {
        ((Unk63C814*)self->page)
            ->vfunc_14(step, touch->status.x, touch->status.y, TouchInput_GetPressed(touch) != 0,
                       TouchInput_GetHeld(touch) != 0, true, context, true);
    }
    for (u32 i = 0; i < 24; i++) {
        if (self->cells[i] != NULL) {
            ((Unk63C814*)self->cells[i])
                ->vfunc_14(step, touch->status.x, touch->status.y, TouchInput_GetPressed(touch) != 0,
                           TouchInput_GetHeld(touch) != 0, true, context, true);
        }
    }
}
#endif
