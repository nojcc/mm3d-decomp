/* armcc 5.04 b82 matched TU. */
/* FUN_004ee530 (0x4EE530): makes the models of a list, and counts them. Written from the game's code. */
#include "global.h"

extern "C" {

ZARInfo* FUN_004ee530(Actor* actor, PlayState* play, s32 count, void** models, s32* indices, s32 withUnk17C) {
    ZARInfo* zarInfo;
    Unk1097F4* mgr;
    s32 made = 0;
    s32 i;

    actor->unk_1D6 = 1;
    zarInfo = Actor_GetObjectZARInfo(actor, play);
    mgr = FUN_001f19e8();
    for (i = 0; i < count; i++) {
        if (indices[i] == -1) {
            models[i] = NULL;
        } else {
            void* cmb = ZARInfo_GetCMBByIndex(zarInfo, indices[i], 1);

            models[i] = FUN_001fd6f4(mgr, cmb, withUnk17C != 0 ? actor->unk_17C : NULL);
            made++;
            D_0064FB70[0]++;
        }
    }
    if (made > 0) {
        D_0064FB70[1]++;
    }
    return zarInfo;
}
}
