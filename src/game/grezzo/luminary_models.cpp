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
// About 36 words off.
typedef struct Unk1983F8Entry {
    /* 0x00 */ Unk1D7194* model;
    /* 0x04 */ void* cmb;
    /* 0x08 */ void* cmbModel;
    /* 0x0C */ Unk79CEC0* lists[3];
    /* 0x18 */ Unk63C030* drawers[3];
    /* 0x24 */ Unk1F202C* samplers[3];
} Unk1983F8Entry; // size = 0x30

typedef struct Unk1983F8Group {
    /* 0x00 */ Unk1983F8Entry entries[3];
    /* 0x90 */ char unk_90[0x60];
} Unk1983F8Group; // size = 0xF0

typedef struct Unk1983F8 {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ Unk1983F8Group groups[1];
} Unk1983F8;

void FUN_001983f8(void* thisx, void* arg, s32 index, u8 count, s32 textureIndex, s32 cmbIndex) {
    static const u32 sListDesc[3] = { 0, 1, 2 };
    static const u32 sDrawerList[3] = { 0, 1, 2 };
    static const u32 sListTexture[3] = { 0, 1, 1 };
    Unk1983F8* self = (Unk1983F8*)thisx;
    ZARInfo* zarInfo = (ZARInfo*)arg;
    Unk1983F8Entry* entries = self->groups[index].entries;
    u32 heap = FUN_001df8b8();
    u32 i;
    u32 j;

    for (i = 0; i < count; i++) {
        Unk1983F8Entry* entry = &entries[i];

        entry->model = new (FUN_001df978(D_0072F7F0, sizeof(Unk1D7194), LOC_Luminary_cpp_463)) Unk1D7194();
        entry->model->unk_000 = FUN_001da234();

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
                entry->drawers[j] = FUN_00167120(heap, entry->lists[sDrawerList[j]], entry->model, 1);
            } else {
                entry->drawers[j] = FUN_001fd604(heap, entry->lists[sDrawerList[j]], entry->model, 1);
                entry->drawers[j]->unk_248 |= 0x80000;
            }
        }

        entry->cmb = ZARInfo_GetCMBByIndex(zarInfo, cmbIndex + i, 1);
        entry->cmbModel = FUN_001fd6f4(FUN_001f19e8(), entry->cmb, entry->model);
    }

    for (; i < 3; i++) {
        entries[i].model = NULL;
        entries[i].cmb = NULL;
        entries[i].cmbModel = NULL;
        entries[i].lists[0] = NULL;
        entries[i].lists[1] = NULL;
        entries[i].lists[2] = NULL;
        entries[i].drawers[0] = NULL;
        entries[i].drawers[1] = NULL;
        entries[i].drawers[2] = NULL;
        entries[i].samplers[0] = NULL;
        entries[i].samplers[1] = NULL;
        entries[i].samplers[2] = NULL;
    }
}
#endif
}
