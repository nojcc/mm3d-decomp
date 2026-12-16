/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount3/z_en_encount3.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D keeps mm's file-level D_809AD810 in PlayState, and func_809AD084
 * returns early when the player is out of range: MM3D's test is an ordered greater-than (bgt), which mm's negated
 * less-than inside the condition does not give. */
#include "game/actors/En_Encount3/z_en_encount3.h"

extern "C" {

void func_809AD084(EnEncount3* self, PlayState* play) {
    if ((self->switchFlag > SWITCH_FLAG_NONE) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->actor);
        return;
    }
    if (self->actor.xzDistToPlayer > self->unk16C) {
        return;
    }
    if ((Player_GetMask(play) == PLAYER_MASK_GARO) && !play->unk_CE04) {
        if (self->timer > 0) {
            self->timer--;
        } else {
            self->child =
                Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, self->childActorId, self->actor.world.pos.x,
                                   self->actor.world.pos.y, self->actor.world.pos.z, 0, 0, 0, self->childParams);
            if (self->child != NULL) {
                self->unk14E++;
                play->unk_CE04 = true;
                self->actionFunc = func_809AD194;
            }
        }
    }
}

void func_809AD1EC(EnEncount3* self, PlayState* play) {
    if (self->unk174 < 0.002f) {
        play->unk_CE04 = false;
        Actor_Kill(&self->actor);
    }
}
}
