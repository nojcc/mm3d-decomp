/* armcc 5.04 b82 matched TU. */
/* FUN_004e7654 (0x4E7654): makes the texture sampler D_0066C468 from a texture of gameplay_keep at its first use
 * (z_eff_spark.cpp(182)). Written from the game's code. */
/* EffectSpark_Update (0x41FFD4) is from zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eff_spark.c. `this` is `self`. MM3D steps by two thirds of each
 * speed and of the gravity (0x41FFFC, 0x420014-0x4200CC), and gives each element a new random number (0x4200D0). */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include "z_eff_spark.h"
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

s32 EffectSpark_Update(void* thisx) {
    EffectSpark* self = (EffectSpark*)thisx;
    EffectSparkElement* elem;
    s32 i;

    for (i = 0; i < self->numElements; i++) {
        elem = &self->elements[i];

        elem->position.x += elem->velocity.x * 2.0f / 3.0f;
        elem->position.y += elem->velocity.y * 2.0f / 3.0f;
        elem->position.z += elem->velocity.z * 2.0f / 3.0f;
        elem->velocity.y += self->gravity * 2.0f / 3.0f;
        elem->unkPosition.x += elem->unkVelocity.x * 2.0f / 3.0f;
        elem->unkPosition.y += elem->unkVelocity.y * 2.0f / 3.0f;
        elem->unkPosition.z += elem->unkVelocity.z * 2.0f / 3.0f;
        elem->unk_24 = Rand_ZeroOne();
    }

    self->timer++;

    if (self->duration < self->timer) {
        return 1;
    } else {
        return 0;
    }
}
}
