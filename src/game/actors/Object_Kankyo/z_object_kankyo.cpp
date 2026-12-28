/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Object_Kankyo/z_object_kankyo.c.
 * ObjectKankyo_Destroy and FUN_004c0a84, mm's ObjectKankyo_Update. `this` is `self`. mm's destroy only kills
 * the actor; MM3D first frees, for params 0, the thirty models at +0xA10 (func_0048E654, 0x489B0C) and the one
 * at +0xA0C (FUN_0020b8b8, 0x489B28), and for params 1 to 4 the one at +0xA08 (0x489B48). */
#include "game/actors/Object_Kankyo/z_object_kankyo.h"

extern "C" {

void ObjectKankyo_Destroy(Actor* thisx, PlayState* play) {
    ObjectKankyo* self = (ObjectKankyo*)thisx;
    s32 i;

    switch (self->actor.params) {
        case 0:
            for (i = 0; i < ARRAY_COUNT(self->models); i++) {
                func_0048E654(&self->models[i]);
            }
            FUN_0020b8b8(FUN_001f1398(), self->unk_A0C);
            self->unk_A0C = NULL;
            break;

        case 1:
        case 2:
        case 3:
        case 4:
            FUN_0020b8b8(FUN_001f1398(), self->unk_A08);
            self->unk_A08 = NULL;
            break;
    }
    Actor_Kill(thisx);
}

void FUN_004c0a84(Actor* thisx, PlayState* play) {
    ObjectKankyo* self = (ObjectKankyo*)thisx;

    self->actionFunc(self, play);
}
}
