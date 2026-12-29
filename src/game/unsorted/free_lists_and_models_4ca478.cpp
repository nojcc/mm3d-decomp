/* armcc 5.04 b82 matched TU. */
/* FUN_004ca478 (0x4CA478): frees the texture samplers and the draw lists this object's actors share. Written from the
 * game's code. FUN_004ca330 (0x4CA330, NON_MATCHING) makes one of the lists, with its texture sampler. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

static Unk79CEC0* sLists[2];
static Unk1F202C* sSamplers[2];

extern "C" {

void FUN_004ca478(void) {
    for (s32 i = 0; i < 2; i++) {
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
// 46 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004ca330(PlayState* play, s32 arg1, s32 arg2, s32 type) {
    if (sLists[type] == NULL) {
        const Unk79CEC0Desc* desc = (type == 0) ? &D_0066D584 : &D_0066D69C;

        sLists[type] = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_g_splash_cpp_204)) Unk79CEC0(desc);
        FUN_001f1a94(sLists[type]);

        if (sSamplers[type] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            sSamplers[type] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_g_splash_cpp_215)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623B18;

            FUN_001f1ebc(sSamplers[type], FUN_001fe7d8(zarInfo, 58)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(sLists[type], 0, (u32)sSamplers[type]);
    }
    return sLists[type];
}
#endif
}
