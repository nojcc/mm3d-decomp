/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c.
 * func_80BFEA94 and func_80BFEB1C, in their own unit so the statics in z_en_bomjima.cpp stay inlined. `this` is
 * `self`. func_80BFE65C is inlined. The hands-on-hips animation is index 1. ACTOR_EN_BOMBAL is 0x211 (0x37B21C). */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

void func_80BFEA94(EnBomjima* self, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_PROP].head;

    while (actor != NULL) {
        if (actor->id != ACTOR_EN_BOMBAL) {
            actor = actor->next;
            continue;
        }

        self->bombal = (EnBombal*)actor;
        Math_Vec3f_Copy(&self->unk_B8C, &actor->world.pos);

        if (self->unk_BD0 == 0) {
            self->unk_BD0 = self->bombal->actor.csId;
        }
        func_80BFEB1C(self);
        break;
    }
}

void func_80BFEB1C(EnBomjima* self) {
    EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_HANDS_ON_HIPS, 1.0f);
    func_80BFE65C(self);
    self->action = 0;
    self->actionFunc = func_80BFEB64;
}
}
