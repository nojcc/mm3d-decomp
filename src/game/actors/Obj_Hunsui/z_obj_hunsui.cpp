/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hunsui/z_obj_hunsui.c. Function body unchanged but for switchFlagOffset and val3,
 * declared at the top of the function as the identical func_80A29A80 in z_bg_dblue_movebg.c declares them (the game's
 * two copies are the same bytes). D_80B9DC70 is a global, so it has a section of its own, placed at 0x68AE60
 * (symbols/data.csv). */
#include "global.h"

extern "C" {

typedef struct {
    /* 0x0 */ u8 unk_00;
    /* 0x1 */ u8 unk_01;
} ObjHansuiStruct; // size = 0x2

ObjHansuiStruct D_80B9DC70[] = {
    { 1, 1 }, { 1, 0 }, { 2, 3 }, { 2, 1 }, { 2, 2 }, { 2, 0 }, { 3, 7 },
    { 3, 3 }, { 3, 5 }, { 3, 1 }, { 3, 6 }, { 3, 2 }, { 3, 4 }, { 3, 0 },
};

s32 func_80B9C450(PlayState* play, s32 switchFlagBase, s32 arg2) {
    s32 sp2C = 1;
    s32 switchFlagOffset;
    s32 val3;

    if (arg2 < ARRAY_COUNT(D_80B9DC70)) {
        switchFlagOffset = D_80B9DC70[arg2].unk_00;
        val3 = D_80B9DC70[arg2].unk_01;

        while (switchFlagOffset--) {
            if ((1 << switchFlagOffset) & val3) {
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

            default:
                break;
        }
    }
    return sp2C;
}
} // extern "C"
