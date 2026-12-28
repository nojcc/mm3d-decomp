/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Kankyo/z_demo_kankyo.c.
 * DemoKakyo_GiantObjectCheck. `this` is `self`. Once the object is loaded the action is FUN_00530784
 * and the check tails into FUN_004f8e8c.
 * DemoKankyo_Destroy is named by the destroy slot of the actor's profile (0x668B7C). Before mm's Actor_Kill, MM3D
 * frees the two entries of +0x1710 and +0x1708 and the object at +0x1704 (a removed call at 0x41BE08). */
#include "game/actors/Demo_Kankyo/z_demo_kankyo.h"

extern "C" {

void DemoKakyo_GiantObjectCheck(DemoKankyo* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->isSafeToDrawGiants = true;
        self->actor.objectSlot = self->objectSlot;
        self->actionFunc = FUN_00530784;
        FUN_004f8e8c(self, play);
    }
}

void DemoKankyo_Destroy(Actor* thisx, PlayState* play) {
    DemoKankyo* self = (DemoKankyo*)thisx;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->unk_1710[i] != NULL) {
            FUN_001b6574(FUN_001df8b8(), self->unk_1710[i]);
            self->unk_1710[i] = NULL;
        }
        if (self->unk_1708[i] != NULL) {
            FUN_001c4514(self->unk_1708[i]);
            FUN_001ccdb4()->Free(self->unk_1708[i]);
            self->unk_1708[i] = NULL;
        }
    }
    if (self->unk_1704 != NULL) {
        RemovedCall(self->unk_1704);
        FUN_001ccdb4()->Free(self->unk_1704);
        self->unk_1704 = NULL;
    }
    Actor_Kill(&self->actor);
}
}
