/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00511504 (0x511504): makes the texture sampler D_0066C34C from a texture of gameplay_keep at its first use
 * (z_eff_shield_particle.cpp(144)). Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include "z_eff_shield_particle.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 17 words off: the game copies the sampler's description through float registers.
void FUN_00511504(PlayState* play) {
    if (D_0066C34C == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, 1))->zarInfo;
        Unk1F1EBCDesc samplerDesc = D_00623598;

        D_0066C34C = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_shield_particle_cpp_144)) Unk1F202C();
        FUN_001f1ebc(D_0066C34C, FUN_001fe7d8(zarInfo, 0x34)->GetUnk4C(), &samplerDesc);
    }
}
#endif
}
