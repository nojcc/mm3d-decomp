/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B224 (include/sound/unk_63b238.h): slot 2 (0x5D35E4) starts one of a voice's banks and counts
 * it in the sound thread's object. Written from the game's code. */
#include "sound/unk_63b238.h"

s32 Unk63B224::vfunc_08(Unk1B5E04* voice, s32 index, void* arg) {
    if (owner->unk_004 != NULL && FUN_0015a78c(owner->unk_004)) {
        Unk5D5420* bank = &voice->unk_134[index];
        Unk5D35E4Local local;
        s32 result = FUN_0060d2f8(&local, bank, &voice->unk_F4[index], arg);

        FUN_001b5c30()->unk_1FC++;
        return result;
    }
    return 0;
}
