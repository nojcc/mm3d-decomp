/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004f9854 (0x4F9854), of z_en_elf.cpp, which the location records of its allocations name (lines 944 and 948):
 * makes the two draw lists, texture samplers and models of the fairy's glow. Written from the game's code; mm draws the
 * glow with display lists. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 50 words off: the game copies the sampler's description through float registers.
void FUN_004f9854(void* arg0, PlayState* play, void* arg2, void* arg3, void* arg4, s32 arg5) {
    Actor* actor = (Actor*)arg0;
    Unk1F202C** samplers = (Unk1F202C**)arg2;
    Unk79CEC0** lists = (Unk79CEC0**)arg3;
    Unk63C030** models = (Unk63C030**)arg4;
    Unk79CEC0Desc* descs[2] = { &D_00675348, &D_00675460 };
    ZARInfo* zarInfo = FUN_001e8010(GAMEPLAY_KEEP, play);
    Unk1F1EBCDesc samplerDesc = { { 0x2601, 0x2601, 0x8370, 0x8370 }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } };
    Mtx34 mtx(2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    s32 i;

    for (i = 1; i >= 0; i--) {
        Unk63BADC* texture = FUN_001fe7d8(zarInfo, i + 34);

        if (arg5) {
            descs[i]->unk_022 = 1;
        } else {
            descs[i]->unk_022 = 2;
        }

        lists[i] = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_en_elf_cpp_944)) Unk79CEC0(descs[i]);
        FUN_001f1a94(lists[i]);

        samplers[i] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_en_elf_cpp_948)) Unk1F202C();
        FUN_001f1ebc(samplers[i], texture->GetUnk4C(), &samplerDesc);
        FUN_001f1e90(lists[i], 0, (u32)samplers[i]);

        models[i] = FUN_00167120(FUN_001df8b8(), lists[i], actor->unk_17C, 1);
        FUN_001fe8a0(&models[i]->unk_1B0, &mtx);
    }
}
#endif
}
