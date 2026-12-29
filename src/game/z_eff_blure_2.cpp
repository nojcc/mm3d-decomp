/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0050d164 (0x50D164): makes the texture sampler D_007987D8 from a texture of gameplay_keep at its first use
 * (z_eff_blure.cpp(644)). The type counts from 1 (0x50D168). Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 27 words off: the game copies the sampler's description through float registers.
void FUN_0050d164(PlayState* play, s32 type) {
    s32 index = type - 1;

    if (D_007987D8[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, 1))->zarInfo;
        Unk1F1EBCDesc samplerDesc = D_006233A0;

        D_007987D8[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_blure_cpp_644)) Unk1F202C();
        FUN_001f1ebc(D_007987D8[index], FUN_001fe7d8(zarInfo, D_0066BB4C[index])->GetUnk4C(), &samplerDesc);
    }
}
#endif
}
