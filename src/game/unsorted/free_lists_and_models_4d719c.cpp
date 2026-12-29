/* armcc 5.04 b82 matched TU. */
/* FUN_004d719c (0x4D719C): frees the texture samplers and the draw lists this object's actors share. Written from the
 * game's code. FUN_004d7060 (0x4D7060, NON_MATCHING) makes one of the lists, with its texture sampler. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

static Unk79CEC0* sLists[4];
static Unk1F202C* sSamplers[4];

extern "C" {

void FUN_004d719c(void) {
    for (s32 i = 0; i < 4; i++) {
        if (sSamplers[i] != NULL) {
            RemovedCall(sSamplers[i]);
            RemovedCall(sSamplers[i]);
            FUN_001dace8(D_0072F7F0, sSamplers[i]);
            sSamplers[i] = NULL;
        }
        if (sLists[i] != NULL) {
            FUN_001c449c(sLists[i]);
            FUN_001c4514(sLists[i]);
            FUN_001dace8(D_0072F7F0, sLists[i]);
            sLists[i] = NULL;
        }
    }
}

#ifdef NON_MATCHING
// About 30 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004d7060(PlayState* play, s32 arg1, s32 arg2, s32 type) {
    if (sLists[type] == NULL) {
        sLists[type] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_dt_bubble_cpp_217)) Unk79CEC0(&D_0066CD04);
        FUN_001f1a94(sLists[type]);

        if (sSamplers[type] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            sSamplers[type] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_dt_bubble_cpp_228)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_006237F8;

            FUN_001f1ebc(sSamplers[type], FUN_001fe7d8(zarInfo, 66)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(sLists[type], 0, (u32)sSamplers[type]);
    }
    return sLists[type];
}
#endif
}
