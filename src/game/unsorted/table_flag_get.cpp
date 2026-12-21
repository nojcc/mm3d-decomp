/* FUN_00611c50 (0x611C50): whether bit <bit> of word <index> of the flag words at +0x248C of FUN_00169074's object
 * is set; FUN_00169118 sets them (callers 0x2D0960 func_80BD59C4 in Bg_Ikana_Shutter and 0x3477E4
 * ObjSwitch_SetSwitchFlagState). functions.h declares the object as void*. Written from the game's code: no
 * zeldaret counterpart. */
#include "global.h"

struct Unk611C50 {
    /* 0x0000 */ char unk_0000[0x248C];
    /* 0x248C */ u32 flags[1];
};

s32 FUN_00611c50(void* base, s32 index, s32 bit) {
    return (((Unk611C50*)base)->flags[index] & (1 << bit)) != 0;
}
