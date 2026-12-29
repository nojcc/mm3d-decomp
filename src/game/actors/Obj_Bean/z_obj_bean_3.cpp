/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bean/z_obj_bean.c.
 * func_80938A5C in its own unit: it inlines func_80937468 and func_80938AA4, and z_obj_bean.cpp already inlines
 * func_80938AA4 into func_80938780. unk_1B2 is 150 and 45, mm's 100 and 30 times 3/2. */
#include "game/actors/Obj_Bean/z_obj_bean.h"

extern "C" {

void func_80938A5C(ObjBean* self, PlayState* play) {
    Actor* bgActor = play->actorCtx.actorLists[ACTORCAT_BG].head;

    while (bgActor != NULL) {
        if ((bgActor->id == ACTOR_EN_HORSE) &&
            (Math3D_Vec3fDistSq(&bgActor->world.pos, &self->dyna.actor.world.pos) < SQ(100.0f))) {
            self->unk_1B2 = 150;
            return;
        }
        bgActor = bgActor->next;
    }
    if (self->unk_1B2 <= 0) {
        func_80938AA4(self);
    }
}
}
