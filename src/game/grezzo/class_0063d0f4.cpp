/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63D0F4, the message window. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063d0f4.h"
#include "grezzo/layout_names.h"
#include "z3Dmessage.h"
#include "z3Dplay.h"
#include <stdio.h>

static inline UiLayout* FindLayout(void* layout, const char* name) {
    return ((UiWidget*)UiLayout_FindWidget(layout, name))->layout;
}

void Unk63D0F4::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);

    plate = UiLayout_FindWidget(this, "plate");
    waitIcon = UiLayout_FindWidget(this, "e_waitIcon");
    itemIcon = UiLayout_FindWidget(this, "itemIcon");
    branchArrow = UiLayout_FindWidget(this, "branchArrow");
    digitsBase = UiLayout_FindWidget(this, "num_base");
    notes = UiLayout_FindWidget(this, "notes");
    for (s32 i = 0; i < 5; i++) {
        char name[8] = { 0 };

        sprintf(name, "num%02d", i);
        digits[i] = UiLayout_FindWidget(this, name);
    }
    for (s32 i = 0; i < 8; i++) {
        char name[8] = { 0 };

        sprintf(name, "note%d", i + 1);
        noteLayouts[i] = FindLayout(this, name);
        noteWidgets[i] = UiLayout_FindWidget(noteLayouts[i], "note");
    }
    MessageMgr_Get();
    {
        const char* name = "e_text";

        text = FindLayout(this, name);
    }
    mainPlate = FindLayout(this, "mainPlate");

    // The names are externs because the game keeps them in another order than the table (layout_names.h).
    const char* names[6] = { D_0063EA24, D_00640DEC, D_00640E2C, D_00640E04, D_00640E14, D_00640DF0 };
    FUN_005fd7c0(this, names, players, 6);

    anims[0] = UiLayout_FindAnim(this, "open");
    anims[1] = UiLayout_FindAnim(this, "close");
    anims[6] = UiLayout_FindAnim(this, "keyWait");
    anims[7] = UiLayout_FindAnim(this, "branchWait");
    anims[2] = UiLayout_FindAnim(this, "mapTelop_display");
    anims[3] = UiLayout_FindAnim(this, "mapTelop_vanish");
    anims[4] = UiLayout_FindAnim(this, "timeTelop_display");
    anims[5] = UiLayout_FindAnim(this, "timeTelop_vanish");
    anims[8] = UiLayout_FindAnim(this, "textFadein");
    anims[9] = UiLayout_FindAnim(this, "textFadeout");
    anims[10] = UiLayout_FindAnim(this, "failure");
    anims[11] = UiLayout_FindAnim(this, "num_base_anim");
    anims[12] = UiLayout_FindAnim(this, "switch_loc_win");
    UiAnimPlayer_SetAnim(players[2], UiLayout_FindAnim(this, "switch_plate_anim"));
    UiAnimPlayer_SetFrame((UiAnimPlayer*)players[2], 1.0f);
    UiAnimPlayer_SetAnim(players[5], UiLayout_FindAnim(this, "switch_plate_alpha"));
    UiAnimPlayer_SetFrame((UiAnimPlayer*)players[5], 1.0f);
    unk_43C = 0;
}

bool Unk63D0F4::vfunc_00() {
    if (play->msgCtx.ocarinaMode == 0x27) {
        if (!FUN_001ae168(play)) {
            return false;
        }
        play->msgCtx.ocarinaMode = OCARINA_MODE_END;
        FUN_001d8a2c(0);
        return true;
    } else if (state == 5 || state == 4) {
        if (!FUN_001ae168(play)) {
            return false;
        }
    } else if (!Message_ShouldAdvance(play)) {
        return false;
    }
    return true;
}
