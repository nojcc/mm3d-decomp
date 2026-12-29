/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004e7654 (0x4E7654): makes the texture sampler D_0066C468 from a texture of gameplay_keep at its first use
 * (z_eff_spark.cpp(182)). Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 17 words off: the game copies the sampler's description through float registers.
void FUN_004e7654(PlayState* play) {
    if (D_0066C468 == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, 1))->zarInfo;
        Unk1F1EBCDesc samplerDesc = D_006235C0;

        D_0066C468 = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_spark_cpp_182)) Unk1F202C();
        FUN_001f1ebc(D_0066C468, FUN_001fe7d8(zarInfo, 0x33)->GetUnk4C(), &samplerDesc);
    }
}
#endif
}
