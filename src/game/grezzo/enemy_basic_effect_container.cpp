/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_0015817c (0x15817C) sets up the pool of enemies' effects: its elements, all free, its three lists and its draw
 * resources. FUN_00232d94 (0x232D94) makes draw resource 1 or 2 at its first use, FUN_00232ed4 (0x232ED4) the last and
 * FUN_0023301c (0x23301C) the first. The location records of their allocations name the file,
 * EnemyBasicEffectContainer.cpp. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_15817c.h"
#include "z_eff_shield_particle.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// Makes a list's head empty; one call for each of the three lists.
static inline void Unk15817CList_Init(Unk15817CNode* list) {
    list->prev = list;
    list->next = list;
}

// 37 words off: the first loop's registers, and armcc takes the free list's address before the loop (game: 0x158248).
void FUN_0015817c(Unk15817C* self, u32 count) {
    u32 i;

    self->count = count;
    self->nodes =
        (Unk15817CNode*)FUN_001df978(D_0072F7F0, count * sizeof(Unk15817CNode), LOC_EnemyBasicEffectContainer_cpp_102);
    Unk15817CList_Init(&self->freeList);
    Unk15817CList_Init(&self->list_3C);
    Unk15817CList_Init(&self->list_70);

    for (i = 0; i < self->count; i++) {
        self->nodes[i].func = NULL;
        self->nodes[i].unk_08 = 0;
        self->nodes[i].model = NULL;
        self->nodes[i].unk_04 = 0;
        self->nodes[i].type = 11;
        self->nodes[i].unk_02 = 0;

        Unk15817CNode* node = &self->nodes[i]; // taken once for its links (0x15824C)

        node->next = &self->freeList;
        node->prev = self->freeList.prev;
        self->freeList.prev->next = node;
        self->freeList.prev = node;
    }

    for (i = 0; i < 4; i++) {
        self->draw[i].drawer = NULL;
        self->draw[i].list = NULL;
        self->draw[i].sampler = NULL;
    }
}
#endif

#ifdef NON_MATCHING
// About 13 words off: the game copies the sampler's description through float registers.
void FUN_00232d94(Unk15817C* self, PlayState* play, s32 index) {
    if (self->draw[index].drawer == NULL) {
        self->draw[index].list =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_EnemyBasicEffectContainer_cpp_1096))
                Unk79CEC0(&D_0064FCE4);
        FUN_001f1a94(self->draw[index].list);

        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        self->draw[index].sampler =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_EnemyBasicEffectContainer_cpp_1104)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_0061D374;

        FUN_001f1ebc(self->draw[index].sampler, FUN_001fe7d8(zarInfo, 0x21)->GetUnk4C(), &samplerDesc);
        FUN_001f1e90(self->draw[index].list, 0, (u32)self->draw[index].sampler);
        self->draw[index].drawer = FUN_001fd604(FUN_001df8b8(), self->draw[index].list, 0, 1);
    }
}
#endif

#ifdef NON_MATCHING
// About 15 words off: the game copies the sampler's description through float registers.
void FUN_00232ed4(Unk15817C* self, PlayState* play) {
    if (self->draw[3].drawer == NULL) {
        self->draw[3].list = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_EnemyBasicEffectContainer_cpp_1183))
            Unk79CEC0(&D_0064FDFC);
        FUN_001f1a94(self->draw[3].list);

        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        self->draw[3].sampler =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_EnemyBasicEffectContainer_cpp_1191)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_0061D3BC;

        FUN_001f1ebc(self->draw[3].sampler, FUN_001fe7d8(zarInfo, 0x3F)->GetUnk4C(), &samplerDesc);
        FUN_001f1e90(self->draw[3].list, 0, (u32)self->draw[3].sampler);
        self->draw[3].drawer = FUN_001fd604(FUN_001df8b8(), self->draw[3].list, 0, 1);
        FUN_0021a1d4(self->draw[3].drawer, D_0061D39C);
    }
}
#endif

#ifdef NON_MATCHING
// About 15 words off: the game copies the sampler's description through float registers.
void FUN_0023301c(Unk15817C* self, PlayState* play) {
    if (self->draw[0].drawer == NULL) {
        self->draw[0].list = new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_EnemyBasicEffectContainer_cpp_1016))
            Unk79CEC0(&D_0064FBCC);
        FUN_001f1a94(self->draw[0].list);

        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        self->draw[0].sampler =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_EnemyBasicEffectContainer_cpp_1024)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_0061D34C;

        FUN_001f1ebc(self->draw[0].sampler, FUN_001fe7d8(zarInfo, 0x45)->GetUnk4C(), &samplerDesc);
        FUN_001f1e90(self->draw[0].list, 0, (u32)self->draw[0].sampler);
        self->draw[0].drawer = FUN_001fd604(FUN_001df8b8(), self->draw[0].list, 0, 1);
        FUN_0021a1d4(self->draw[0].drawer, D_0061D32C);
    }
}
#endif
}
