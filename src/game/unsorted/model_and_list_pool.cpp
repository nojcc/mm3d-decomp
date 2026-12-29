/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00160c1c (0x160C1C), of actor_util.cpp, which the location records of its allocations name (lines 134 and 151):
 * makes 80 models of one CMB, and 64 draw lists with a model each. Written from the game's code. */
#include "global.h"
#include "source_locations.h"
#include "unk_160c1c.h"

extern "C" {

#ifdef NON_MATCHING
// About 21 words off.
void FUN_00160c1c(Unk160C1C* self, PlayState* play) {
    Color_RGBAf color = { 1.0f, 1.0f, 1.0f, 1.0f };
    Unk160C1CDesc desc = D_0061D200;
    struct Unk1097F4* maker;
    s32 i;

    self->cmb = ZARInfo_GetCMBByIndex(play->objectCtx.slots[(u8)play->objectCtx.unk_1[1]].size == 0
                                          ? NULL
                                          : &play->objectCtx.slots[(u8)play->objectCtx.unk_1[1]].zarInfo,
                                      15, 1);
    self->unk_04 = 0;
    self->unk_06 = 80;
    self->unk_0E = 64;
    self->unk_1C = (Unk160C1CBlock*)FUN_001df978(D_0072F7F0, sizeof(Unk160C1CBlock), LOC_actor_util_cpp_134);
    self->unk_00 = self->unk_1C->models;
    self->unk_18 = self->unk_1C->entries;
    self->unk_10 = self->unk_1C->unk_A40;
    self->unk_14 = self->unk_1C->lists;

    maker = FUN_001f19e8();
    for (i = 0; i < self->unk_06; i++) {
        self->unk_00[i] = FUN_001fd6f4(maker, self->cmb, NULL);
        FUN_001e884c(FUN_001f26c8(self->unk_00[i]), 1);
    }

    for (i = 0; i < self->unk_0E; i++) {
        desc.entries = &self->unk_18[i];
        desc.unk_11C = 0;

        void* mem = FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_actor_util_cpp_151);

        self->unk_14[i] = mem != NULL ? FUN_00194bd4((Unk79CEC0*)mem, (const Unk79CEC0Desc*)&desc) : NULL;
        FUN_001f1a94(self->unk_14[i]);
        self->unk_10[i] = FUN_00167120(FUN_001df8b8(), self->unk_14[i], 0, 1);
        FUN_00167b10(self->unk_10[i], 0, &color);
    }
    self->unk_0C = 0;
}
#endif
}
