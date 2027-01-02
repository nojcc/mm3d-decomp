/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A650 (include/grezzo/class_0063a650.h), a screen. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. FUN_0060a8fc (0x60A8FC) tells which
 * masks' cells are lit, where mm's KaleidoScope_DrawMaskSelect reads gMaskPlayerFormSlotRestrictions.
 * OnButton (0x5BCFD0) is written from the game's code: it lets a held button go and, when the touch ends on it, presses
 * the game's buttons for unk_48's two, or for the cell that unk_261 names. It is not placed: defining it makes the
 * compiler copy it into the second base's thunk, and the game's thunk at 0x61529C calls 0x5BCFD0. */
#include "grezzo/class_0063a650.h"

void Unk63A650::vfunc_08() {
    Unk63A8AC::vfunc_08();
}

void Unk63A650::vfunc_10() {
    Unk63A8AC::vfunc_10();
}

int Unk63A650::vfunc_18(UiScreenContext* context) {
    return Unk63A8AC::vfunc_18(context);
}

void Unk63A650::vfunc_38(UiScreenContext* context) {
    Unk63A8AC::vfunc_38(context);
    if (unk_28 != NULL) {
        UiLayout_Calc(unk_28, 1.0f / 30.0f);
    }
}

void Unk63A650::DrawCursor() {
    u32 i;

    Unk63A8AC::DrawCursor();
    if (unk_28 != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), unk_28, LAYOUT_DRAW_QUEUE_TOUCH_5, 1);
    }
    for (i = 0; i < ARRAY_COUNT(unk_50); i++) {
        UiLayout* layout = unk_50[i];

        if (layout != NULL) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), layout, LAYOUT_DRAW_QUEUE_TOUCH_5, 2);
        }
    }
}

void Unk63A650::vfunc_30(UiScreenContext* context) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (unk_28 != NULL) {
        layoutMgr.Destroy(unk_28);
        unk_28 = NULL;
    }
    Unk63A8AC::vfunc_30(context);
}

int Unk63A650::vfunc_2C(UiScreenContext* context) {
    vfunc_38(context);
    if (!Unk63A8AC::vfunc_2C(context)) {
        return false;
    }
    return !unk_30->playing;
}

void Unk63A650::vfunc_28(UiScreenContext* context) {
    vfunc_44();
    UiAnimPlayer_Play(unk_30, unk_38, 0, 0.0f);
    if (unk_3C->anim != unk_44) {
        UiAnimPlayer_Play(unk_3C, unk_44, 0, 0.0f);
    }
    Unk63A8AC::vfunc_28(context);
}

Vec3f* Unk63A650::vfunc_4C(s32 column, s32 row) {
    return &cellPositions[row][column];
}

#ifdef NON_MATCHING
// The body matches 0x5BCFD0. Defining it also emits the second base's thunk, and armcc copies the body into that
// thunk. The game's thunk at 0x61529C is 24 bytes and calls 0x5BCFD0, so this cannot be placed.
bool Unk63A650::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    UiStateLayout* held = GetHeldButton();
    s32 column;
    s32 row;
    bool isCell = FindCell(button, &column, &row);

    if (!arg3) {
        if (held == button) {
            if (!isCell) {
                button->SetState(0);
            }
            D_00656010 = NULL;
            if (!arg4) {
                if (unk_48[0] == button) {
                    FUN_00609f28(&D_00729000, 2);
                } else if (unk_48[1] == button || (isCell && unk_261[0] == column && unk_261[1] == row)) {
                    FUN_00609f28(&D_00729000, 1);
                }
            }
        }
    } else if (arg4 && held == button && !isCell) {
        button->SetState(0);
    }
    return false;
}
#endif

bool Unk63A650::FUN_0060a8fc(UiScreenContext* context, u8 item) {
    if (item == ITEM_NONE || item == ITEM_MASK_DEKU || item == ITEM_MASK_GORON || item == ITEM_MASK_ZORA ||
        item == ITEM_MASK_FIERCE_DEITY) {
        return false;
    }
    if (context->owner != NULL) {
        PlayState* play = context->owner->gameState;

        if (play != NULL && play->unk_13D == 4) {
            Player* player = GET_PLAYER(play);

            if (player->currentMask != PLAYER_MASK_NONE && GET_CUR_FORM_BTN_ITEM(player->unk_20C) == item) {
                return false;
            }
        }
    }
    return true;
}
