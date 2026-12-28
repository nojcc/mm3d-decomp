/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Driftice/z_obj_driftice.c.
 * ObjDriftice_Update in its own unit so it does not reschedule func_80A674C4. The player-on-top check is
 * FUN_004ec7dc.
 * func_80A671CC is mm's body; it is here because func_80A674C4 calls it. */
#include "game/actors/Obj_Driftice/z_obj_driftice.h"

extern "C" {

void func_80A671CC(ObjDriftice* self) {
    self->actionFunc = func_80A671E0;
}

#ifdef NON_MATCHING
// 10 words off, same size. The counter update stays in r0; the game writes it through r1.
void ObjDriftice_Update(Actor* thisx, PlayState* play) {
    ObjDriftice* self = (ObjDriftice*)thisx;

    if (FUN_004ec7dc(&self->dyna)) {
        if (self->unk_248 < 0) {
            self->unk_248 = 1;
        } else {
            self->unk_248++;
        }
    } else {
        if (self->unk_248 > 0) {
            self->unk_248 = -1;
        } else {
            self->unk_248--;
        }
    }

    self->dyna.actor.shape.rot.y += self->unk_244;
    self->actionFunc(self, play);

    if (OBJDRIFTICE_GET_ROT(&self->dyna.actor) && (self->dyna.actor.flags & ACTOR_FLAG_INSIDE_CULLING_VOLUME)) {
        func_80A66E30(self->unk_220, self);
    }
}
#endif
}
