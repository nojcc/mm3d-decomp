/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00160480 (0x160480), of z_lights.cpp by its allocations' source lines: makes the light context's draw list, its
 * texture sampler and the object that draws them. Written from the game's code: mm has nothing like it. */
#include <new>
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include "z_eff_shield_particle.h"

extern "C" {

#ifdef NON_MATCHING
// About 70 words off: the game copies the sampler's description through float registers first (0x160564).
void FUN_00160480(PlayState* play, LightContext* lightCtx) {
    Unk79CEC0Desc desc;
    Unk79CEC0* list;
    Unk63BADC* texture;
    Unk1F1EBCDesc samplerDesc;

    lightCtx->unk_18 = NULL;
    lightCtx->unk_20 = NULL;

    FUN_001f20c4(&desc, 0x48);
    desc.unk_020 = 2;
    desc.unk_022 = 1;
    desc.unk_018 = 0;
    FUN_001f2264(&desc, true);
    FUN_001f227c(&desc, true);
    FUN_001f19f8(&desc, false);

    list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_lights_cpp_1171);
    if (list != NULL) {
        list = FUN_001f592c(list, &desc);
    }
    lightCtx->unk_18 = list;
    FUN_001f1a94(lightCtx->unk_18);

    texture = FUN_001fe7d8(&Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, 1))->zarInfo, 0x22);
    samplerDesc = D_00626190;
    lightCtx->unk_1C = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_lights_cpp_1195)) Unk1F202C();
    FUN_001f1ebc(lightCtx->unk_1C, texture->unk_4C, &samplerDesc);
    FUN_001f1e90(lightCtx->unk_18, 0, (u32)lightCtx->unk_1C);
    lightCtx->unk_20 = FUN_001fd604(FUN_001df8b8(), lightCtx->unk_18, 0, 1);
    FUN_0021a1d4(lightCtx->unk_20, D_00626150);
}
#endif
}
