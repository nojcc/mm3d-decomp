/* armcc 5.04 b82 matched TU. */
/* FUN_004c15c4 (0x4C15C4): makes a model of the object it has. FUN_0016083c (0x16083C): makes a model of an object,
 * and counts it. Written from the game's code. */
#include "global.h"

static inline ZARInfo* LoadObject(PlayState* play, s32 slot) {
    FUN_001f13a4(&play->objectCtx, slot);
    return &Object_GetLoadedEntry(play, slot)->zarInfo;
}

extern "C" {

void* FUN_004c15c4(Actor* self, PlayState* play, s32 cmbIndex) {
    ZARInfo* zarInfo;
    Unk1097F4* mgr;

    self->unk_1D6 = 1;
    FUN_001f13a4(&play->objectCtx, self->objectSlot);
    zarInfo = &Object_GetLoadedEntry(play, self->objectSlot)->zarInfo;
    mgr = FUN_001f19e8();
    return FUN_001fd6f4(mgr, ZARInfo_GetCMBByIndex(zarInfo, cmbIndex, 0), self->unk_17C);
}

void* FUN_0016083c(PlayState* play, s16 objectId, s32 cmbIndex, void* arg3) {
    s32 slot = Object_GetSlot(&play->objectCtx, objectId);
    ZARInfo* zarInfo;
    void* model;
    Unk1097F4* mgr;

    zarInfo = LoadObject(play, slot);
    mgr = FUN_001f19e8();
    model = FUN_001fd6f4(mgr, ZARInfo_GetCMBByIndex(zarInfo, cmbIndex, 1), arg3);
    D_0064FB70[3]++;
    return model;
}
}
