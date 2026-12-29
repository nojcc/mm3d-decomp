/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0015a3f0 (0x15A3F0), of Luminary.cpp, which the location records of its allocations name (lines 716 and 723):
 * makes the two draw lists, texture samplers and models of each of the sky's two groups' four glows. Written from the
 * game's code. */
#include "global.h"
#include "source_locations.h"
#include "unk_62164c.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 23 words off.
void FUN_0015a3f0(Unk169AEC* self, PlayState* play) {
    ObjectEntry* objectEntry = Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP));
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 2; i++) {
        ZARInfo* zarInfo = &objectEntry->zarInfo;
        Unk169AECGroup* entry = &self->groups[i];
        u32 handle = FUN_001df8b8();

        for (j = 0; j < 4; j++) {
            Unk169AECGlow* glow = &entry->glows[j];

            for (k = 0; k < 2; k++) {
                glow->lists[k] =
                    new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_Luminary_cpp_716)) Unk79CEC0(&D_0062164C.desc);
                FUN_001f1a94(glow->lists[k]);

                Unk63BADC* texture = FUN_001fe7d8(zarInfo, 0x2E);

                glow->samplers[k] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_Luminary_cpp_723)) Unk1F202C();
                FUN_001f1ebc(glow->samplers[k], texture->GetUnk4C(), &D_00621C44);
                FUN_00194bb4(glow->lists[k], 0, texture);
                FUN_001f1e90(glow->lists[k], 0, (u32)glow->samplers[k]);
            }
            Unk63C030* drawer = (Unk63C030*)FUN_001fd604(handle, glow->lists[0], (s32)entry->parts[0].unk_00, 1);

            drawer->unk_248 |= 0x80000;
            glow->unk_10 = drawer;
            glow->unk_14 = FUN_00167120(handle, glow->lists[1], entry->parts[0].unk_00, 1);
        }
    }
    self->unk_1EE = 1;
}
#endif
}
