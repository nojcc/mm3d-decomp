/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Boat/z_obj_boat.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the steps of
 * ObjBoat_SetRotations (0x29B) and of the tumble (0x535, 0x29B and 0x14D) are mm's 0x3E8, 0x7D0, 0x3E8 and 0x1F4 scaled
 * for 30 frames a second. ObjBoat_SetRotations is static: MM3D inlines it.
 * FUN_003b2178 (mm's ObjBoat_Destroy) also frees MM3D's model (0x3B2194). */
#include "game/actors/Obj_Boat/z_obj_boat.h"

extern "C" {

static void ObjBoat_SetRotations(ObjBoat* self) {
    self->angle += 0x29B;
    self->dyna.actor.world.pos.y = Math_SinS(self->angle) + self->dyna.actor.home.pos.y;
    self->dyna.actor.shape.rot.x = Math_SinS(self->angle) * 100.0f;
    self->dyna.actor.shape.rot.z = Math_SinS(self->angle * 2) * 50.0f;
}

#ifdef NON_MATCHING
// 10 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void ObjBoat_UpdateCutscene(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    ObjBoat* self = (ObjBoat*)thisx;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_511)) {
        CsCmdActorCue* cue = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_511)];

        if (self->cueId != cue->id) {
            self->dyna.actor.shape.rot.x = cue->rot.x;
            if (cue->id != 1) {
                Path* path = &play->setupPathList[OBJBOAT_GET_PATH_INDEX(&self->dyna.actor)];

                if (cue->id == 3) {
                    path = &play->setupPathList[path->additionalPathIndex];
                }

                self->maxPointIndex = path->count;
                self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
                Math_Vec3s_ToVec3f(&self->dyna.actor.world.pos, self->pathPoints);
                self->dyna.actor.speed = cue->rot.z * (45.0f / 0x2000);
                self->pathPoints++;
                self->curPointIndex = 1;
            }

            self->cueId = cue->id;
        } else {
            if (cue->id != 1) {
                Vec3f posTarget;
                f32 distRemaining;

                Math_Vec3s_ToVec3f(&posTarget, self->pathPoints);
                distRemaining = Math_Vec3f_StepTo(&self->dyna.actor.world.pos, &posTarget, self->dyna.actor.speed);
                if ((self->curPointIndex < self->maxPointIndex) && (distRemaining < self->dyna.actor.speed)) {
                    self->pathPoints++;
                    self->curPointIndex++;
                }
            }

            if (cue->id != 3) {
                ObjBoat_SetRotations(self);
                if (cue->id == 2) {
                    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_PIRATE_SHIP);
                }
            } else {
                // Tumble in the air
                self->dyna.actor.shape.rot.y += 0x535;
                self->dyna.actor.shape.rot.x += 0x29B;
                self->dyna.actor.shape.rot.z += 0x14D;
            }
        }
    }
}
#endif

void FUN_003b2178(Actor* thisx, PlayState* play) {
    ObjBoat* self = (ObjBoat*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    func_0048E654(&self->model);
}
}
