/* armcc 5.04 b82 matched TU. */
/* FUN_004ca678 (0x4CA678): frees the texture samplers and the draw lists this object's actors share. Written from the
 * game's code. FUN_004ca4fc (0x4CA4FC, NON_MATCHING) makes one of the lists of z_eff_ss_kirakira.cpp, with its texture
 * sampler. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include "z3Dobject.h"
#include <new>

static Unk79CEC0* sLists[9];
static Unk1F202C* sSamplers[9];

extern "C" {

void FUN_004ca678(void) {
    for (s32 i = 0; i < 9; i++) {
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
// 35 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004ca4fc(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (sLists[index] == NULL) {
        const Unk79CEC0Desc* desc;

        if (index == 8) {
            desc = &D_0066DD30;
        } else if (index == 7) {
            desc = &D_0066DE48;
        } else {
            desc = &D_0066DC18;
        }
        sLists[index] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_kirakira_cpp_343)) Unk79CEC0(desc);
        FUN_001f1a94(sLists[index]);

        if (sSamplers[index] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            sSamplers[index] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_kirakira_cpp_356)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623DFC;
            Unk63BADC* texture;

            if (index == 8) {
                texture = FUN_001fe7d8(zarInfo, 55);
            } else {
                texture = FUN_001fe7d8(zarInfo, 54);
            }
            FUN_001f1ebc(sSamplers[index], texture->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(sLists[index], 0, (u32)sSamplers[index]);
    }
    return sLists[index];
}
#endif
}
