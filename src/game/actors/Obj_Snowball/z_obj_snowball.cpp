/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. ObjSnowball_Update
 * (NON_MATCHING) clears the shadow at the end while MM3D's unk_2D6 is set. */
#include "game/actors/Obj_Snowball/z_obj_snowball.h"

extern "C" {

void func_80B02D58(ObjSnowball* self, PlayState* play) {
    s32 temp_v0 = func_800A8150(OBJSNOWBALL_GET_SWITCH_FLAG(&self->actor));

    if (temp_v0 >= 0) {
        Item_DropCollectible(play, &self->actor.home.pos, (OBJSNOWBALL_GET_7F00(&self->actor) << 8) | temp_v0);
    }
}

#ifdef NON_MATCHING
// 22 words off: the game reads home.rot.y into r0 and keeps play in r1 for Actor_TextboxIsClosing (armcc uses r1 and
// moves play back), and stores the flags in each branch where armcc shares one store.
void ObjSnowball_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjSnowball* self = (ObjSnowball*)thisx;
    s32 sp24 = false;

    if (self->actor.home.rot.y == 1) {
        if (self->unk_211 != 0) {
            if (Actor_TextboxIsClosing(&self->actor, play)) {
                self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                self->unk_211 = 0;
            }
        } else if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
            self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            self->unk_211 = 1;
        } else if (self->actor.isLockedOn) {
            sp24 = true;
        }
    }

    self->actionFunc(self, play);

    if (sp24 && (self->actionFunc == func_80B04350)) {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }

    if ((self->actor.floorPoly != NULL) && (self->actor.projectedPos.z < 920.0f)) {
        if (self->actor.projectedPos.z > 400.0f) {
            self->actor.shape.shadowAlpha = (920 - (s32)self->actor.projectedPos.z) >> 2;
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        } else if (self->actor.projectedPos.z > -30.0f) {
            self->actor.shape.shadowAlpha = 130;
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        } else {
            self->actor.shape.shadowDraw = NULL;
        }
    } else {
        self->actor.shape.shadowDraw = NULL;
    }

    if (self->unk_2D6 != 0) {
        self->actor.shape.shadowDraw = NULL;
    }
}
#endif

// 0x4AA160, mm's ObjSnowball_Draw by the draw slot of the actor's profile (0x68BE08): draws the model with a
// copy of the actor's matrix.
void FUN_004aa160(Actor* thisx, PlayState* play) {
    ObjSnowball* self = (ObjSnowball*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
