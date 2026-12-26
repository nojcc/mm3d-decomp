/* armcc 5.04 b82 matched TU. */
/* What file select's buttons call. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The class's destructor is not defined here, so this file does not
 * emit the vtable. */
#include "grezzo/class_0063a570.h"

bool Unk63A570::vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context) {
    if (button->state == 3) {
        return false;
    }
    button->SetState(2);
    if (GetHeldButton() != NULL) {
        GetHeldButton()->SetState(0);
    }
    if (unk_00C->playing) {
        return true;
    }
    D_00656010 = button;
    switch (page) {
        case 0:
            if (!FindPlate(button)) {
                break;
            }
            FUN_005b7a3c(this, cursor);
            if (unk_5D8[cursor]) {
                if (unk_4E0->anim != unk_598) {
                    UiAnimPlayer_Play(unk_4E0, unk_598, 0, 0.0f);
                }
                FUN_005b93c0(this, cursor);
            } else if (unk_4E0->anim != unk_59C) {
                UiAnimPlayer_Play(unk_4E0, unk_59C, 0, 0.0f);
            }
            break;
        case 1:
            if (unk_038 == button) {
                cursor = 0;
            } else if (unk_03C == button) {
                cursor = 1;
            } else if (unk_05C == button) {
                cursor = 2;
            } else if (unk_040 == button) {
                cursor = 3;
            } else {
                break;
            }
            UiAnimPlayer_SetFrame(unk_5AC, cursor + 1);
            break;
        case 2:
            if (!FindPlate(button)) {
                break;
            }
            FUN_005b7a3c(this, cursor);
            if (unk_5D8[cursor]) {
                if (unk_4E0->anim != unk_598) {
                    UiAnimPlayer_Play(unk_4E0, unk_598, 0, 0.0f);
                }
                FUN_005b93c0(this, cursor);
            } else if (unk_4E0->anim != unk_59C) {
                UiAnimPlayer_Play(unk_4E0, unk_59C, 0, 0.0f);
            }
            break;
    }
    return true;
}

bool Unk63A570::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    UiStateLayout* held = GetHeldButton();

    if (arg3 && held == button) {
        button->SetState(2);
    }
    return false;
}

bool Unk63A570::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    UiStateLayout* held = GetHeldButton();

    if (!arg3) {
        if (held == button) {
            button->SetState(0);
            D_00656010 = NULL;
            if (!arg4) {
                if (unk_034 == button) {
                    FUN_00609f28(&D_00729000, 2);
                } else {
                    switch (page) {
                        case 0:
                            if (plates[0]->button == button || plates[1]->button == button ||
                                plates[2]->button == button) {
                                FUN_00609f28(&D_00729000, 1);
                            }
                            break;
                        case 1:
                            if (unk_038 == button || unk_03C == button || unk_040 == button || unk_05C == button) {
                                FUN_00609f28(&D_00729000, 1);
                            }
                            break;
                        case 2:
                            if (plates[0]->button == button || plates[1]->button == button ||
                                plates[2]->button == button) {
                                FUN_00609f28(&D_00729000, 1);
                            }
                            break;
                    }
                }
            }
        }
    } else if (arg4 && held == button) {
        button->SetState(0);
    }
    return false;
}
