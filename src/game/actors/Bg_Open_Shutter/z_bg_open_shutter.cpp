/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Open_Shutter/z_bg_open_shutter.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * BgOpenShutter_Init makes the actor's model with FUN_001f4fec(actor, play, &model, 0, NULL) after
 * DynaPolyActor_Init, and its mesh is FUN_00334434(actor, play, 0) where mm's is
 * &object_open_obj_Colheader_001640. */
#include "game/actors/Bg_Open_Shutter/z_bg_open_shutter.h"

extern "C" {

#ifdef NON_MATCHING
// 1 instruction off: the game stores the fall speed before the action, where this stores the action between loading
// 0.0f and storing it, whichever of the two comes first here.
void BgOpenShutter_Update(Actor* thisx, PlayState* play2) {
    BgOpenShutter* self = (BgOpenShutter*)thisx;
    PlayState* play = play2;
    s32 cueChannel;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_124)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_124);
        if (play->csCtx.actorCues[cueChannel]->id == BGOPENSHUTTER_DOOR_OPEN) {
            if (self->actionFunc == func_80ACAD88) {
                Actor_PlaySfx(&self->slidingDoor.dyna.actor, NA_SE_EV_SLIDE_DOOR_OPEN);
                self->actionFunc = func_80ACAE5C;
                self->slidingDoor.dyna.actor.velocity.y = 0.0f;
            }
            self->unk_164 = 0;
        } else if (play->csCtx.actorCues[cueChannel]->id == BGOPENSHUTTER_DOOR_CLOSED) {
            if (self->actionFunc == func_80ACAE5C) {
                Actor_PlaySfx(&self->slidingDoor.dyna.actor, NA_SE_EV_SLIDE_DOOR_CLOSE);
                self->actionFunc = func_80ACAEF0;
            }
        }
    }
    self->actionFunc(self, play);
}
#endif

void BgOpenShutter_Init(Actor* thisx, PlayState* play) {
    BgOpenShutter* self = (BgOpenShutter*)thisx;

    Actor_ProcessInitChain(&self->slidingDoor.dyna.actor, sBgOpenShutterInitChain);
    DynaPolyActor_Init(&self->slidingDoor.dyna, DYNA_TRANSFORM_POS);
    FUN_001f4fec(&self->slidingDoor.dyna.actor, play, &self->model, 0, NULL);
    DynaPolyActor_LoadMesh(play, &self->slidingDoor.dyna,
                           (CollisionHeader*)FUN_00334434(&self->slidingDoor.dyna.actor, play, 0));
    self->actionFunc = func_80ACAD88;
}

// 0x4D6274, mm's BgOpenShutter_Draw by the draw slot of the actor's profile (0x65E0E8): draws the model with a copy
// of the actor's matrix, made by a plain call.
void FUN_004d6274(Actor* thisx, PlayState* play) {
    BgOpenShutter* self = (BgOpenShutter*)thisx;
    MtxF mtx;

    FUN_001fe8a0(&mtx, &self->slidingDoor.dyna.actor.modelMtx);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
