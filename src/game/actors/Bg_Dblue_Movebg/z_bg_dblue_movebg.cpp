/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Dblue_Movebg/z_bg_dblue_movebg.c. Function bodies unchanged but for `this`, which
 * is `self` in C++ as in zeldaret/oot3d; mm's file-level sCsIdList (func_80A2AAB8) is PlayState's unk_CE0A in
 * MM3D. D_80A2B870 is a global, so it has a section of its own, placed at 0x65C938 (symbols/data.csv). */
#include "game/actors/Bg_Dblue_Movebg/z_bg_dblue_movebg.h"

extern "C" {

u8 D_80A2B870[][2] = {
    { 0x01, 0x01 }, { 0x01, 0x00 }, { 0x02, 0x03 }, { 0x02, 0x01 }, { 0x02, 0x02 }, { 0x02, 0x00 }, { 0x03, 0x07 },
    { 0x03, 0x03 }, { 0x03, 0x05 }, { 0x03, 0x01 }, { 0x03, 0x06 }, { 0x03, 0x02 }, { 0x03, 0x04 }, { 0x03, 0x00 },
};

s32 FUN_00411550(PlayState* play, s32 switchFlagBase, s32 arg2) {
    s32 sp2C = 1;
    s32 switchFlagOffset;
    s32 val2;

    if (arg2 < 14) {
        switchFlagOffset = D_80A2B870[arg2][0];
        val2 = D_80A2B870[arg2][1];

        while (switchFlagOffset--) {
            if ((1 << switchFlagOffset) & val2) {
                if (!Flags_GetSwitch(play, switchFlagBase + switchFlagOffset)) {
                    sp2C = 0;
                    break;
                }
            } else if (Flags_GetSwitch(play, switchFlagBase + switchFlagOffset)) {
                sp2C = 0;
                break;
            }
        }
    } else {
        sp2C = 0;
        switch (arg2) {
            case 14:
                if (!Flags_GetSwitch(play, switchFlagBase)) {
                    sp2C = 1;
                }

                if (Flags_GetSwitch(play, switchFlagBase + 1) && Flags_GetSwitch(play, switchFlagBase + 2) &&
                    Flags_GetSwitch(play, switchFlagBase + 3)) {
                    sp2C += 2;
                }
                break;

            case 15:
                if (!Flags_GetSwitch(play, switchFlagBase) ||
                    (Flags_GetSwitch(play, switchFlagBase + 1) && Flags_GetSwitch(play, switchFlagBase + 2) &&
                     Flags_GetSwitch(play, switchFlagBase + 3))) {
                    sp2C = 1;
                }
                break;
        }
    }
    return sp2C;
}

void func_80A2AAB8(BgDblueMovebg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 sp18;

    if (self->unk_180-- <= 0) {
        CutsceneManager_Stop(self->csIdList[0]);
    }

    sp18 = false;
    if ((self->unk_1D0 > 0) && ((play->unk_CE0A[0] >= 0) || (play->unk_CE0A[1] >= 0))) {
        if (CutsceneManager_GetCurrentCsId() != CS_ID_NONE) {
            sp18 = true;
        }
    }

    if (!sp18 && (self->unk_180 <= 0)) {
        self->unk_1D0--;

        if (self->unk_1D0 == 1) {
            self->dyna.pushForce = 0.0f;
            player->stateFlags1 |= PLAYER_STATE1_20;
            player->stateFlags2 &= ~PLAYER_STATE2_10;
        }

        if (self->unk_1D0 <= 0) {
            player->stateFlags1 &= ~PLAYER_STATE1_20;
            self->actionFunc = func_80A2A714;
        }
    }
}
} // extern "C"
