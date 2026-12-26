/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B07C (include/sound/unk_63b07c.h): slots 4 and 5, and slot 2 (NON_MATCHING). The destructor
 * is not defined here, so this file does not emit the vtable. No assert string names the file, so the name is a
 * placeholder. No zeldaret counterpart. */
#include "sound/unk_63b07c.h"

#ifdef NON_MATCHING
// 3 words off, their order: the game stores the byte before it takes its address, RVCT after. The same with a signed
// parameter, with a local s8 and with a word parameter.
u8 Unk63B07C::vfunc_08(void* arg1, void* arg2, u8 arg3, s32 arg4) {
    return vfunc_10(arg1, arg2, arg4, arg3);
}
#endif

s32 Unk63B07C::vfunc_10(void* arg1, void* arg2, s32 arg3, const s8& arg4) {
    if (!unk_54) {
        return 16;
    }
    return (u8)unk_04->FUN_005d20cc(arg1, arg2, NULL, this, arg4, arg3);
}

u8 Unk63B07C::vfunc_14(void* arg1, void* arg2, s32 arg3, void* arg4, const s8& arg5) {
    if (!unk_54) {
        return 16;
    }
    return unk_04->FUN_005d20cc(arg1, arg2, arg4, this, arg5, arg3);
}
