/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0014f0b4 (0x14F0B4), of z_fbdemo_wipe3.cpp, which the location records of its allocations name (lines 269 and
 * 301): makes what D_00687DDC holds, a draw list, its model and five texture samplers. FUN_0014f248 frees them. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 30 words off.
void FUN_0014f0b4(PlayState* play) {
    s32 i;

    if (D_00687DDC.unk_0 == NULL) {
        D_00687DDC.unk_0 = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_fbdemo_wipe3_cpp_269))
            Unk79CEC0((const Unk79CEC0Desc*)D_00687DDC.desc);
        FUN_001f1a94(D_00687DDC.unk_0);
        D_00687DDC.unk_4 = FUN_00167120(FUN_001df8b8(), D_00687DDC.unk_0, 0, 1);
        Vec3f_Set(&D_00687DDC.unk_4->unk_0C, 400.0f, 240.0f, 0.0f);
        D_00687DDC.unk_4->unk_248 |= 0x10;
    }

    ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;
    Unk1F1EBCDesc samplerDesc = D_0062546C;

    if (D_00687DDC.unk_C == NULL) {
        D_00687DDC.unk_C = (Unk1F202C*)FUN_001df978(D_0072F7F0, 5 * sizeof(Unk1F202C), LOC_z_fbdemo_wipe3_cpp_301);
        for (i = 0; i < 5; i++) {
            new (&D_00687DDC.unk_C[i]) Unk1F202C();
        }
        for (i = 0; i < 5; i++) {
            FUN_001f1ebc(&D_00687DDC.unk_C[i], FUN_001fe7d8(zarInfo, 0x4C + i)->GetUnk4C(), &samplerDesc);
        }
    }
}
#endif
}
