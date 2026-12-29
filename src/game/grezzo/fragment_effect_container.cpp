/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00168050 (0x168050), of FragmentEffectContainer.cpp, which the location records of its allocations name: makes
 * the draw list, the texture sampler and the model of each of two objects that is loaded. Written from the game's code.
 */
#include "global.h"
#include "source_locations.h"
#include "unk_168050.h"
#include "z_eff_shield_particle.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 23 words off: registers.
void FUN_00168050(void* thisx, PlayState* play) {
    Unk168050* self = (Unk168050*)thisx;
    u32 heap = FUN_001df8b8();

    for (s32 i = 0; i < 2; i++) {
        s32 slot = Object_GetSlot(&play->objectCtx, D_0061D3E4[i].objectId);

        if (slot == -1) {
            self->unk_00[i] = NULL;
            self->unk_08[i] = NULL;
            self->unk_10[i] = NULL;
            self->unk_18[i] = 0;
            continue;
        }

        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, slot)->zarInfo;
        Unk79CEC0* list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_FragmentEffectContainer_cpp_169);

        self->unk_08[i] = list != NULL ? FUN_00194bd4(list, (const Unk79CEC0Desc*)D_0061D3E4[i].desc) : list;
        FUN_001f1a94(self->unk_08[i]);
        self->unk_10[i] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_FragmentEffectContainer_cpp_173)) Unk1F202C();
        FUN_001f1ebc(self->unk_10[i], FUN_001fe7d8(zarInfo, D_0061D3E4[i].textureIndex)->GetUnk4C(),
                     &D_0061D3E4[i].samplerDesc);
        FUN_001f1e90(self->unk_08[i], 0, (u32)self->unk_10[i]);
        self->unk_00[i] = (Unk168050Obj*)FUN_001fd604(heap, self->unk_08[i], 0, 1);
        self->unk_18[i] = 1;
    }
}
#endif
}
