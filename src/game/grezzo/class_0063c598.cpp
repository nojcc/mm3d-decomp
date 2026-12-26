/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C598. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c598.h"
#include "grezzo/layout_names.h"

Unk63C598::Unk63C598() {
    ready = false;
}

Unk63C598::~Unk63C598() {
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C598::vfunc_1C(void* arg) {
    const char* playerNames[] = { D_00640C6C, D_00640C4C, D_00640C40, D_00640C34, D_00640B88, D_00640B7C, D_00640C60 };
    const char* animNames[] = { D_00640C24, D_00640BFC, D_00640BEC, D_00640BDC, D_00640BCC, D_00640BBC, D_00640C14 };
    s32 i;

    Unk63C814::vfunc_1C(arg);
    for (i = 0; i < 7; i++) {
        players[i] = UiLayout_FindPlayer(this, playerNames[i]);
        UiAnimPlayer_SetAnim(players[i], UiLayout_FindAnim(this, animNames[i]));
        ((UiAnimPlayer*)players[i])->speed = 0.0f;
    }
    inOutPlayer = UiLayout_FindPlayer(this, "in_out_anim_player");
    {
        const char* inOutNames[] = { D_00640B94, D_00640BA8 };

        for (i = 0; i < 2; i++) {
            inOutAnims[i] = UiLayout_FindAnim(this, inOutNames[i]);
        }
    }
    iconComp = (UiWidget*)UiLayout_FindWidget(this, "icon_comp");
    tenHour = UiLayout_FindWidget(this, "ten_hour");
    ready = true;
}

// 0x5F8958: shows or hides iconComp.
extern "C" void FUN_005f8958(Unk63C598* self, bool visible) {
    UiWidgetPlace_SetVisible(&self->iconComp->place, visible);
}
