/* armcc 5.04 b82 matched TU. */
/* FUN_005c0f74 (0x5C0F74): builds the item buttons' column the Items and Masks screens share (include/z3Dui.h): its
 * four buttons, its tabs, the drop spot and the two icons being moved. No assert string names the file, so the name is
 * a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a7fc.h"
#include "grezzo/ui_layouts.h"
#include "grezzo/layout_names.h"

static inline UiLayout* GetLayout(UiWidget* widget) {
    return widget->layout;
}

static inline void SetListener(UiLayout* cell, UiButtonListener* listener) {
    ((ItemIconButton*)cell)->listener = listener;
}

void FUN_005c0f74(ItemScreen* self, UiLayout* page, UiButtonListener* listener) {
    LayoutManager& layoutMgr = LayoutManager::Get();
    u16 id = layoutMgr.FindId("Joker.Main.Play.ItemIconButton");

    FUN_00159864(FUN_001598a0(page, "right_item_set_l", 0), D_006568B8, (void**)self->buttonSpots, 4);
    for (s32 i = 0; i < 4; i++) {
        self->buttonSlots[i] = GetLayout(self->buttonSpots[i]);
    }
    for (u32 i = 0; i < 4; i++) {
        self->buttonIcons[i] = layoutMgr.Create(id, LAYOUT_CREATE_FLAGS);
        SetListener(self->buttonIcons[i], listener);

        Vec3f* pos = &((PlaceElement*)self->buttonSpots[i]->element)->pos;

        self->vtable->setCellPos(self, self->buttonColumn, i, pos);
    }
    self->inAnim = UiLayout_FindAnim(page, "in_right_set_anim");
    self->outAnim = UiLayout_FindAnim(page, "out_right_set_anim");
    self->player = (UiAnimPlayer*)UiLayout_FindPlayer(page, "rightPaneTransition");
    {
        const char* names[3] = { D_0063FA30, D_006420B8, D_006420C4 };

        for (u32 i = 0; i < 3; i++) {
            self->tabs[i] = (UiLayout*)FUN_001598a0(page, names[i], 1);
            SetListener(self->tabs[i], listener);
        }
    }
    for (u32 i = 0; i < 4; i++) {
        self->buttonFrames[i] = (UiWidget*)UiLayout_FindWidget(page, D_006568C8[i]);
    }
    self->unk_68 = layoutMgr.CreateByName("Joker.Main.Play.SubMenu.DropSpot");
    UiWidgetPlace_SetVisible(&self->unk_68->root.place, false);

    UiAnimPlayer* player = (UiAnimPlayer*)UiLayout_FindPlayer(self->unk_68, "main");

    UiAnimPlayer_Play(player, UiLayout_FindAnim(self->unk_68, "idle"), 1, 0.0f);
    id = layoutMgr.FindId("Joker.Main.ItemIcon");
    self->unk_6C = layoutMgr.Create(id, LAYOUT_CREATE_FLAGS);
    ItemIcon_SetCount((ItemIcon*)self->unk_6C, 0);
    FUN_00601bf0((ItemIcon*)self->unk_6C, false);
    FUN_00601c34((ItemIcon*)self->unk_6C, 2);
    self->unk_70 = layoutMgr.Create(id, LAYOUT_CREATE_FLAGS);
    ItemIcon_SetCount((ItemIcon*)self->unk_70, 0);
    FUN_00601bf0((ItemIcon*)self->unk_70, false);
    FUN_00601c34((ItemIcon*)self->unk_70, 3);
}
