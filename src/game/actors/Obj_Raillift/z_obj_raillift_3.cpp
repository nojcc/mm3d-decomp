/* armcc 5.04 b82. NON_MATCHING: see FUN_004a9ed0. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Raillift/z_obj_raillift.c: FUN_004a9ed0, mm's ObjRaillift_Update by the
 * update slot of the actor's profile (0x68BBD8). Obj_Danpeilift's update (0x4CE054) has the same code. Body as mm's but
 * for `this`, which is `self` in C++ as in zeldaret/oot3d; FUN_004ec7dc is mm's DynaPolyActor_IsPlayerOnTop. CopyF32
 * copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Raillift/z_obj_raillift.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off: for the child's z the game loads the float into r0 and the child into r1, armcc the other way round
// (plain assignments tried: 7 and 9 off).
void FUN_004a9ed0(Actor* thisx, PlayState* play) {
    f32 step;
    ObjRaillift* self = (ObjRaillift*)thisx;

    self->actionFunc(self, play);
    Actor_SetFocus(&self->dyna.actor, 10.0f);
    if (self->cutsceneTimer > 0) {
        self->cutsceneTimer--;
        if (self->cutsceneTimer == 0) {
            CutsceneManager_Stop(self->dyna.actor.csId);
        }
    }
    if (OBJRAILLIFT_REACT_TO_PLAYER_ON_TOP(thisx)) {
        f32 target;

        self->isPlayerOnTopPrev = self->isPlayerOnTop;
        self->isPlayerOnTop = FUN_004ec7dc(&self->dyna) ? true : false;
        if ((self->isPlayerOnTop != self->isPlayerOnTopPrev) && (self->maxHeight < 1.0f)) {
            self->cycle = -0x8000;
            self->maxHeight = 6.0f;
        }
        self->cycle += 0xCE4;
        Math_StepToF(&self->maxHeight, 0.0f, 0.12f);
        step = self->isPlayerOnTop ? Math_CosS(fabsf(self->cycleSpeed) * 2048.0f) + 0.02f
                                   : Math_SinS(fabsf(self->cycleSpeed) * 2048.0f) + 0.02f;
        target = self->isPlayerOnTop ? -8.0f : 0.0f;
        Math_StepToF(&self->cycleSpeed, target, step);
        self->dyna.actor.shape.yOffset = ((Math_SinS(self->cycle) * self->maxHeight) + self->cycleSpeed) * 10.0f;
    }
    if ((OBJRAILLIFT_GET_TYPE(thisx) == DEKU_FLOWER_PLATFORM) && (self->dyna.actor.child != NULL)) {
        if (self->dyna.actor.child->update == NULL) {
            self->dyna.actor.child = NULL;
        } else {
            CopyF32(&self->dyna.actor.child->world.pos.x, &self->dyna.actor.world.pos.x);
            self->dyna.actor.child->world.pos.y =
                self->dyna.actor.world.pos.y + (self->dyna.actor.shape.yOffset * self->dyna.actor.scale.y);
            CopyF32(&self->dyna.actor.child->world.pos.z, &self->dyna.actor.world.pos.z);
        }
    }
}
#endif
}
