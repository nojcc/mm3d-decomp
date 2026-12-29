/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_001983f8 (0x1983F8): Luminary.cpp's setup of a group of up to three models, each with three draw lists, their
 * texture samplers and drawers. The unused ones are cleared. Written from the game's code. */
#include <new>
#include "z3Dmath.h"
#include "global.h"
#include "unk_17f1f4.h"
#include "unk_62164c.h"
#include "unk_14d7a4.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 34 words off.
void FUN_001983f8(Unk169AEC* self, ZARInfo* zarInfo, s32 index, u8 count, s32 textureIndex, s32 cmbIndex) {
    static const u32 sListDesc[3] = { 0, 1, 2 };
    static const u32 sDrawerList[3] = { 0, 1, 2 };
    static const u32 sListTexture[3] = { 0, 1, 1 };
    Unk169AECPart* entries = self->groups[index].parts;
    u32 heap = FUN_001df8b8();
    u32 i;
    u32 j;

    for (i = 0; i < count; i++) {
        Unk169AECPart* entry = &entries[i];

        entry->unk_00 = new (FUN_001df978(D_0072F7F0, sizeof(Unk1D7194), LOC_Luminary_cpp_463)) Unk1D7194();
        entry->unk_00->unk_000 = FUN_001da234();

        for (j = 0; j <= 2; j++) {
            Unk63BADC* texture;

            entry->lists[j] = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_Luminary_cpp_471))
                Unk79CEC0((const Unk79CEC0Desc*)&D_0062164C.lists[sListDesc[j]]);
            FUN_001f1a94(entry->lists[j]);

            texture = FUN_001fe7d8(zarInfo, sListTexture[j] + textureIndex + i * 2);

            const Unk1F1EBCDesc samplerDesc[2] = {
                { { 0x2601, 0x2601, 0x812F, 0x812F }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
                { { 0x2601, 0x2601, 0x812F, 0x8370 }, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
            };

            entry->samplers[j] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_Luminary_cpp_500)) Unk1F202C();
            FUN_001f1ebc(entry->samplers[j], texture->GetUnk4C(), &samplerDesc[j == 2]);
            FUN_00194bb4(entry->lists[j], 0, texture);
            FUN_001f1e90(entry->lists[j], 0, (u32)entry->samplers[j]);
        }

        for (j = 0; j <= 2; j++) {
            if (j != 1) {
                entry->unk_18[j] = FUN_00167120(heap, entry->lists[sDrawerList[j]], entry->unk_00, 1);
            } else {
                entry->unk_18[j] = FUN_001fd604(heap, entry->lists[sDrawerList[j]], entry->unk_00, 1);
                entry->unk_18[j]->unk_248 |= 0x80000;
            }
        }

        entry->cmb = ZARInfo_GetCMBByIndex(zarInfo, cmbIndex + i, 1);
        entry->model = FUN_001fd6f4(FUN_001f19e8(), entry->cmb, entry->unk_00);
    }

    for (; i < 3; i++) {
        entries[i].unk_00 = NULL;
        entries[i].cmb = NULL;
        entries[i].model = NULL;
        entries[i].lists[0] = NULL;
        entries[i].lists[1] = NULL;
        entries[i].lists[2] = NULL;
        entries[i].unk_18[0] = NULL;
        entries[i].unk_18[1] = NULL;
        entries[i].unk_18[2] = NULL;
        entries[i].samplers[0] = NULL;
        entries[i].samplers[1] = NULL;
        entries[i].samplers[2] = NULL;
    }
}
#endif
}
