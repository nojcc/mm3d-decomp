/* armcc 5.04 b82 matched TU. */
/* Unk63CD68::FUN_00602ea8 (0x602EA8): closes the object at vtable 0x63CD68: gives its layout back, takes its listed
 * object off the list and frees it, and clears the fields its constructor clears. FUN_00602890's allocation names
 * the source file, ExtraPadCheckDialog.cpp (line 127, 0x60290C); nothing names the class, so its name is a placeholder.
 * No zeldaret counterpart.
 * FUN_00602890 (0x602890) opens it: makes the popup window's layout and the object it lists. The game stores that
 * object's address before constructing it (0x602920), and OptionsScreen_Init does the same (0x5A3D7C). */
#include "grezzo/class_0063a708.h"
#include "grezzo/class_0063ca20.h"
#include "grezzo/class_0063ce90.h"
#include "source_locations.h"
#include <new>

void Unk63CD68::FUN_00602890(PlayState* play) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    FUN_00602ea8();
    this->play = play;
    unk_08 = (UiDialogLayout*)layoutMgr.CreateByName("Joker.Main.PopupWindow");
    unk_08->unk_200 = play;
    unk_18 = (Unk63CE90*)FUN_001df978(D_0072F7F0, sizeof(Unk63CE90), LOC_ExtraPadCheckDialog_cpp_127);
    new (unk_18) Unk63CE90(this);
    Unk63C114::Get().Add(unk_18);
    unk_0C = 0;
    unk_10 = 0.0f;
    unk_14 = 0;
}

void Unk63CD68::FUN_00602ea8() {
    LayoutManager& layouts = LayoutManager::Get();

    D_00656010 = NULL;
    if (unk_08 != NULL) {
        layouts.Destroy((UiLayout*)unk_08);
        unk_08 = NULL;
    }
    if (unk_18 != NULL) {
        Unk63C114::Get().Remove(unk_18);
        unk_18->~Unk63C114Item();
        FUN_001dace8(D_0072F7F0, unk_18);
        unk_18 = NULL;
    }
    unk_0C = 0;
    unk_10 = 0.0f;
    play = NULL;
    unk_14 = 0;
}
