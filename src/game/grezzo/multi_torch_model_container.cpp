/* armcc 5.04 b82 matched TU. */
/* FUN_00168400 (0x168400), of MultiTorchModelContainer.cpp, which the location record of its allocation names: adds an
 * entry for a material animation's id, up to four. The search for the id compares the id of entries[count] on every
 * turn (0x16843C, 0x168460), not of entries[i]. Written from the game's code. */
#include "global.h"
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
}
