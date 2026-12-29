/* armcc 5.04 b82 matched TU. */
/* FUN_004c99cc (0x4C99CC): frees the texture samplers and the draw lists this object's actors share. Written from the
 * game's code. FUN_004c985c (0x4C985C, NON_MATCHING) makes one of the lists of z_eff_ss_hitmark.cpp, with its texture
 * sampler. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include "z3Dobject.h"
#include <new>

static Unk79CEC0* sLists[10];
static Unk1F202C* sSamplers[10];

extern "C" {

void FUN_004c99cc(void) {
    for (s32 i = 0; i < 10; i++) {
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
// About 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004c985c(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (sLists[index] == NULL) {
        const Unk79CEC0Desc* desc = index != 9 ? &D_0066D7E0 : &D_0066D8F8;

        sLists[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_hitmark_cpp_493)) Unk79CEC0(desc);
        FUN_001f1a94(sLists[index]);

        if (sSamplers[index] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            sSamplers[index] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_hitmark_cpp_506)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623B98;
            Unk4C985CTextures textures = D_00623BC0;

            FUN_001f1ebc(sSamplers[index], FUN_001fe7d8(zarInfo, textures.index[index])->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(sLists[index], 0, (u32)sSamplers[index]);
    }
    return sLists[index];
}
#endif
}
