/* armcc 5.04 b82 matched TU. */
/* MM3D's model slots: FUN_004d196c frees each model slot (void**) of its list up to NULL, counting the models down in
 * D_0064FB70[0] and the lists in D_0064FB70[1] (FUN_001f4fec makes them and counts them up); FUN_004ff040 does the same
 * for an array of count slots. func_003B9C2C makes one
 * model, counting both up, and func_0048E654 frees it. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"
#include <stdarg.h>

extern "C" {

extern s32 D_0064FB70[2]; // the live models, and the lists that made them

void FUN_004d196c(void* owner, ...) {
    void* mgr;
    va_list args;
    s32 count = 0;
    void** slot;

    mgr = FUN_001f19e8();
    va_start(args, owner);
    while (true) {
        slot = va_arg(args, void**);
        if (slot == NULL) {
            break;
        }
        if (*slot == NULL) {
            continue;
        }
        D_0064FB70[0]--;
        count++;
        FUN_001ee4b4(mgr, *slot);
        *slot = NULL;
    }
    va_end(args);
    if (count > 0) {
        D_0064FB70[1]--;
    }
}

void FUN_004ff040(void* owner, s32 count, void** slots) {
    void* mgr;
    s32 freed = 0;
    s32 i;

    mgr = FUN_001f19e8();
    for (i = 0; i < count; i++) {
        if (slots[i] != NULL) {
            D_0064FB70[0]--;
            freed++;
            FUN_001ee4b4(mgr, slots[i]);
            slots[i] = NULL;
        }
    }
    if (freed > 0) {
        D_0064FB70[1]--;
    }
}

void* func_003B9C2C(Actor* actor, PlayState* play, s32 index, s32 arg3) {
    ZARInfo* zarInfo;
    void* mgr;
    void* model;

    actor->unk_1D6 = true;
    FUN_001f13a4(&play->objectCtx, actor->objectSlot);
    zarInfo = Actor_GetObjectZARInfo(actor, play);
    mgr = FUN_001f19e8();
    model = FUN_001fd6f4(mgr, ZARInfo_GetCMBByIndex(zarInfo, index, 1), arg3 ? actor->unk_17C : NULL);
    D_0064FB70[0]++;
    D_0064FB70[1]++;
    return model;
}

void func_0048E654(void** model) {
    void* m;

    if (model == NULL) {
        return;
    }
    m = *model;
    if (m != NULL) {
        D_0064FB70[0]--;
        D_0064FB70[1]--;
        FUN_001ee4b4(FUN_001f19e8(), m);
    }
    *model = NULL;
}

#ifdef NON_MATCHING
// 6 words off: the game loads play from the stack before it stores unk_1D6.
ZARInfo* FUN_001f4fec(Actor* actor, PlayState* play, ...) {
    ZARInfo* zarInfo;
    void* mgr;
    va_list args;
    s32 count = 0;
    void** slot;
    s32 index;

    actor->unk_1D6 = true;
    zarInfo = Actor_GetObjectZARInfo(actor, play);
    mgr = FUN_001f19e8();
    va_start(args, play);
    while (true) {
        slot = va_arg(args, void**);
        if (slot == NULL) {
            break;
        }
        index = va_arg(args, s32);
        if (index < 0) {
            continue;
        }
        *slot = FUN_001fd6f4(mgr, ZARInfo_GetCMBByIndex(zarInfo, index, 1), actor->unk_17C);
        D_0064FB70[0]++;
        count++;
    }
    va_end(args);
    if (count > 0) {
        D_0064FB70[1]++;
    }
    return zarInfo;
}
#endif
}
