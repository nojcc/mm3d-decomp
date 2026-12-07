/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Bigicicle/z_obj_bigicicle.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's icicle shakes for 75 frames where mm's shakes for 50, so
 * func_80AE9180 scales the shake by 2/3. */
#include "game/actors/Obj_Bigicicle/z_obj_bigicicle.h"
#include "game/actors/Obj_Ice_Poly/z_obj_ice_poly.h"

extern "C" {

void func_80AE9258(ObjBigicicle* self, PlayState* play) {
    Actor* itemAction;
    f32 temp_f0;
    ObjIcePoly* icePoly;

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);

    itemAction = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;

    while (itemAction != NULL) {
        if (itemAction->id == ACTOR_OBJ_ICE_POLY) {
            icePoly = (ObjIcePoly*)itemAction;
            temp_f0 = self->actor.world.pos.y - icePoly->actor.world.pos.y;
            if ((temp_f0 < icePoly->colliders1[0].dim.height) && (temp_f0 > 0.0f) &&
                (Actor_WorldDistXZToActor(&self->actor, &icePoly->actor) < icePoly->colliders1[0].dim.radius)) {
                Flags_SetSwitch(play, OBJBIGICLE_GET_SWITCH_FLAG(&self->actor));
                self->actionFunc = func_80AE939C;
                return;
            }
        }
        itemAction = itemAction->next;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actionFunc = func_80AE939C;
    } else {
        Collider_UpdateCylinder(&self->actor, &self->collider1);
        Collider_UpdateCylinder(&self->actor, &self->collider2);
    }
}

void func_80AE8FD4(ObjBigicicle* self, PlayState* play) {
    if ((self->collider1.base.acFlags & AC_HIT) ||
        ((self->collider2.base.acFlags & AC_HIT) && (self->collider2.elem.acHitElem->atDmgInfo.dmgFlags & 0x3820))) {
        if ((self->unk_148 == 0) || (self->unk_149 == 1)) {
            CutsceneManager_Queue(self->actor.csId, 1);
            self->actionFunc = func_80AE9090;
            return;
        }

        func_80AE8DE4(self, play);
        self->unk_149++;
        self->unk_14A = 75;
        self->actionFunc = func_80AE9180;
    }
}

void func_80AE9180(ObjBigicicle* self, PlayState* play) {
    self->unk_14A--;

    if (self->unk_14A > 0) {
        self->unk_14A--;
        self->actor.shape.rot.x =
            BINANG_ADD((s32)(Rand_CenteredFloat(0x580) * (0.02f * (2.0f / 3)) * self->unk_14A), 0x4000);
        self->actor.shape.rot.z = Rand_CenteredFloat(0x580) * (0.02f * (2.0f / 3)) * self->unk_14A;
    } else {
        self->actor.shape.rot.x = 0x4000;
        self->actor.shape.rot.z = 0;
        CutsceneManager_Stop(self->actor.csId);
        self->actionFunc = func_80AE8FD4;
    }
}
}
