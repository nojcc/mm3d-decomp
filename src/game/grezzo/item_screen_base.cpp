/* armcc 5.04 b82 matched TU. */
/* Functions of the Items screens' base (include/z3Dui.h): the Items screen's slot 34, which falls into the button
 * column's getter after it (the branch is armlink's --branchnop NOP; the getter is in item_screen_base_2.cpp), and the
 * base's slots 16 and 17, which open and close the title bar.
 * No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

UiLayout* FUN_005bfda0(ItemScreen* self, s32 column, s32 row) {
    if (column == 5) {
        return FUN_005bfdc4(self, row);
    }
    return self->cells[row * 5 + column];
}

void FUN_005c13cc(ItemScreen* self) {
    RemovedCall(self);
    FUN_00133adc(self->titleBar);
    UiAnimPlayer_Play(self->player, self->inAnim, 0, 0.0f);
}

void FUN_00133af4(ItemScreen* self) {
    FUN_005a15a8(self);
    FUN_00133b0c(self->titleBar);
}

ItemIcon* FUN_005c0f5c(ItemScreen* self, s32 column, s32 row) {
    return self->vtable->getCell(self, column, row)->icon;
}

s32 FUN_005c2250(ItemScreen* self, UiLayout* layout, s32* row) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->buttonIcons[i] == layout) {
            if (row != NULL) {
                *row = i;
            }
            return true;
        }
    }
    return false;
}

void FUN_005bfcbc(ItemScreen* self) {
    ((Unk63A0DC*)self)->Unk63A0DC::vfunc_08();
    self->titleBar = UiCommonLayouts::Get().GetLayout(6);
    self->topDim = UiCommonLayouts::Get().GetLayout(5);
}

// Slot 10: on the way to the main screen, closes the title bar and plays the way out.
void FUN_005c2944(ItemScreen* self, UiScreenContext* context) {
    ((Unk63A0DC*)self)->Unk63A0DC::vfunc_28(context);
    FUN_005c21a0(self);
    if (UiScreenMgr::IsSame(context->nextScreen, UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN))) {
        ((Unk63A0DC*)self)->vfunc_44();
        UiAnimPlayer_Play(self->player, self->outAnim, 0, 0.0f);
        Audio_PlaySfx(0x100076D);
    }
    FUN_005a1c88(context->owner);
}

void ItemScreen_DrawBase(ItemScreen* self, UiScreenContext* context) {
    ((Unk63A0DC*)self)->Unk63A0DC::DrawCursor();
    LayoutDrawManager* manager = LayoutDrawManager_Get();

    LayoutDrawManager_Draw(manager, self->titleBar, 3, 1);
    LayoutDrawManager_Draw(manager, self->topDim, 0, 0);
    LayoutDrawManager_Draw(manager, self->unk_68, 5, 3);
    if (self->unk_9E) {
        LayoutDrawManager_Draw(manager, self->unk_70, 5, 3);
    }
    if (self->state != 1 && self->state != 11) {
        for (u32 i = 0; i < 4; i++) {
            UiLayout* icon = self->buttonIcons[i];
            s32 order;
            if (self->held[0] == (UiLayout*)((ItemIconButton*)icon)->icon ||
                self->held[1] == (UiLayout*)((ItemIconButton*)icon)->icon) {
                continue;
            }
            if (icon == D_00656010) {
                order = 7;
            } else if ((UiLayout*)self->vtable->getCell(self, self->cursorColumn, self->cursorRow) == icon) {
                order = 4;
            } else if (FUN_0060a640(self) &&
                       (UiLayout*)self->vtable->getCell(self, self->unk_1A, self->unk_1B) == icon) {
                order = 3;
            } else {
                order = 2;
            }
            LayoutDrawManager_Draw(manager, icon, 5, order);
        }
        if (self->state == 7) {
            return;
        }
    }
    for (u32 i = 0; i < 2; i++) {
        if (self->held[i] != NULL) {
            LayoutDrawManager_Draw(manager, self->held[i], 5, 7);
        }
    }
}
