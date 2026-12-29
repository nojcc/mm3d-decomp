/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00475800 (0x475800): the draw list of z_eff_ss_blast.cpp, made with its texture sampler at the first use
 * (z_eff_ss_blast.cpp(200) and (213)). Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// 15 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_00475800(PlayState* play) {
    if (D_0066C584.list == NULL) {
        D_0066C584.list = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_blast_cpp_200))
            Unk79CEC0((const Unk79CEC0Desc*)D_0066C584.desc);
        FUN_001f1a94(D_0066C584.list);

        if (D_0066C584.sampler == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            D_0066C584.sampler =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_blast_cpp_213)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623608;

            FUN_001f1ebc(D_0066C584.sampler, FUN_001fe7d8(zarInfo, 0x38)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066C584.list, 0, (u32)D_0066C584.sampler);
    }
    return D_0066C584.list;
}
#endif
}
