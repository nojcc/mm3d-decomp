/* armcc 5.04 b82 matched TU. */
/* FUN_00168400 (0x168400), of MultiTorchModelContainer.cpp, which the location record of its allocation names: adds an
 * entry for a material animation's id, up to four. The search for the id compares the id of entries[count] on every
 * turn (0x16843C, 0x168460), not of entries[i]. Written from the game's code.
 * FUN_001682a8 (0x1682A8, NON_MATCHING) makes the container's draw list, its three texture samplers and its model. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_168600.h"
#include <new>

extern "C" {

void FUN_00168400(Unk168600* self, s32 id) {
    if (self->count >= 4) {
        return;
    }

    for (s32 i = 0; i < self->count; i++) {
        if (self->entries[self->count].id == id) {
            return;
        }
    }

    CmabResource* anim = FUN_001f269c(self->zarInfo, id);

    self->entries[self->count].id = id;
    self->entries[self->count].unk_0 =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk17E3C4), LOC_MultiTorchModelContainer_cpp_346)) Unk17E3C4();
    FUN_0017e3c4(self->entries[self->count].unk_0, self->cmb, anim);
    self->entries[self->count].unk_0->player->SetSpeed(1.0f);
    self->entries[self->count].unk_0->player->SetLoop(1);
    self->count++;
}

#ifdef NON_MATCHING
// About 20 words off: registers, and the order of the loop's addresses.
void FUN_001682a8(Unk168600* self, PlayState* play) {
    self->zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

    Unk79CEC0* list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_MultiTorchModelContainer_cpp_141);
    if (list != NULL) {
        list = FUN_0017db0c(list, &D_006501A0);
    }
    self->unk_04 = list;
    FUN_001f1a94(self->unk_04);

    for (s32 i = 0; i < 3; i++) {
        Unk63BADC* texture = FUN_001fe7d8(self->zarInfo, D_006502F4[i]);

        self->unk_14[i] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_MultiTorchModelContainer_cpp_188)) Unk1F202C();
        FUN_001f1ebc(self->unk_14[i], texture->GetUnk4C(), &D_0061D76C[i]);
        FUN_001f1e90(self->unk_04, i, (u32)self->unk_14[i]);
    }

    self->unk_00 = FUN_00167030(FUN_001df8b8(), self->unk_04, 0, 1);
    FUN_0020af3c(self->unk_00, D_006502C4);
    self->cmb = ZARInfo_GetCMBByIndex(self->zarInfo, 0x75, 1);
}
#endif
}
