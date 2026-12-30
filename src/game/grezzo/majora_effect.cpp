/* armcc 5.04 b82 matched TU. */
/* FUN_005ef31c (0x5EF31C), of MajoraEffect.cpp, which the location records of its allocations name (lines 356 to 417):
 * makes an effect's draw list with its three texture samplers, its model, and a second model that is animated. Written
 * from the game's code; no zeldaret counterpart.
 * FUN_005ef4b0 (0x5EF4B0) frees all of it; each sampler goes to two calls the linker removed first (0x5EF510,
 * 0x5EF51C). For an effect with two samplers, FUN_005ef79c (0x5EF79C, lines 175 to 227, NON_MATCHING) makes it as
 * FUN_005ef31c does, and FUN_005ef93c (0x5EF93C) frees it as FUN_005ef4b0 does (0x5EF99C, 0x5EF9A8). */
#include "global.h"
#include "source_locations.h"
#include "unk_majora_effect.h"
#include "z_eff_shield_particle.h"
#include <new>

extern "C" {

void FUN_005ef31c(Unk5EF31C* self, ZARInfo* zarInfo, s32 arg2) {
    Unk79CEC0* list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_MajoraEffect_cpp_356);
    self->unk_08 = list != NULL ? FUN_0017db0c(list, &D_00650040) : list;
    FUN_001f1a94(self->unk_08);

    for (s32 i = 0; i < 3; i++) {
        Unk63BADC* texture = FUN_001fe7d8(zarInfo, D_00650194[i]);

        self->unk_0C[i] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_MajoraEffect_cpp_403)) Unk1F202C();
        FUN_001f1ebc(self->unk_0C[i], texture->GetUnk4C(), &D_0061D6F4[i]);
        FUN_001f1e90(self->unk_08, i, (u32)self->unk_0C[i]);
    }

    self->unk_00 = (Unk167030*)FUN_00167030(FUN_001df8b8(), self->unk_08, arg2, 1);
    FUN_0020af3c(self->unk_00, D_00650164);

    void* cmb = ZARInfo_GetCMBByIndex(zarInfo, 9, 1);
    CmabResource* cmab = FUN_001f269c(zarInfo, 4);

    self->unk_04 = new (FUN_001df978(D_0072F7F0, sizeof(Unk17E3C4), LOC_MajoraEffect_cpp_417)) Unk17E3C4();
    FUN_0017e3c4(self->unk_04, cmb, cmab);
    self->unk_04->player->SetSpeed(1.0f);
    self->unk_04->player->SetLoop(0);
}

void FUN_005ef4b0(Unk5EF31C* self) {
    if (self->unk_04 != NULL) {
        FUN_0017e448(self->unk_04);
        FUN_001dace8(D_0072F7F0, self->unk_04);
        self->unk_04 = NULL;
    }
    if (self->unk_00 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_00);
        self->unk_00 = NULL;
    }
    for (s32 i = 0; i < 3; i++) {
        if (self->unk_0C[i] != NULL) {
            RemovedCall(self->unk_0C[i]);
            RemovedCall(self->unk_0C[i]);
            FUN_001dace8(D_0072F7F0, self->unk_0C[i]);
            self->unk_0C[i] = NULL;
        }
    }
    if (self->unk_08 != NULL) {
        self->unk_08->FUN_001c449c();
        self->unk_08->~Unk79CEC0();
        FUN_001dace8(D_0072F7F0, self->unk_08);
        self->unk_08 = NULL;
    }
}

#ifdef NON_MATCHING
// About 15 words off: when the texture's data is read.
void FUN_005ef79c(Unk5EF79C* self, ZARInfo* zarInfo, s32 arg2) {
    Unk79CEC0* list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_MajoraEffect_cpp_175);
    self->unk_08 = list != NULL ? FUN_0017db0c(list, &D_0064FF1C) : list;
    FUN_001f1a94(self->unk_08);

    for (s32 i = 0; i < 2; i++) {
        Unk63BADC* texture = FUN_001fe7d8(zarInfo, D_0064FF14[i]);

        self->unk_0C[i] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_MajoraEffect_cpp_212)) Unk1F202C();
        FUN_001f1ebc(self->unk_0C[i], texture->GetUnk4C(), &D_0061D6A4[i]);
        FUN_001f1e90(self->unk_08, i, (u32)self->unk_0C[i]);
    }

    self->unk_00 = (Unk167030*)FUN_00167030(FUN_001df8b8(), self->unk_08, arg2, 1);
    FUN_0020af3c(self->unk_00, D_006B1DC8);
    self->unk_00->unk_2B0 = -1000.0f;

    void* cmb = ZARInfo_GetCMBByIndex(zarInfo, 13, 1);
    CmabResource* cmab = FUN_001f269c(zarInfo, 2);

    self->unk_04 = new (FUN_001df978(D_0072F7F0, sizeof(Unk17E3C4), LOC_MajoraEffect_cpp_227)) Unk17E3C4();
    FUN_0017e3c4(self->unk_04, cmb, cmab);
    self->unk_04->player->SetSpeed(1.0f);
    self->unk_04->player->SetLoop(0);
}
#endif

void FUN_005ef93c(Unk5EF79C* self) {
    if (self->unk_04 != NULL) {
        FUN_0017e448(self->unk_04);
        FUN_001dace8(D_0072F7F0, self->unk_04);
        self->unk_04 = NULL;
    }
    if (self->unk_00 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_00);
        self->unk_00 = NULL;
    }
    for (s32 i = 0; i < 2; i++) {
        if (self->unk_0C[i] != NULL) {
            RemovedCall(self->unk_0C[i]);
            RemovedCall(self->unk_0C[i]);
            FUN_001dace8(D_0072F7F0, self->unk_0C[i]);
            self->unk_0C[i] = NULL;
        }
    }
    if (self->unk_08 != NULL) {
        self->unk_08->FUN_001c449c();
        self->unk_08->~Unk79CEC0();
        FUN_001dace8(D_0072F7F0, self->unk_08);
        self->unk_08 = NULL;
    }
}
}
