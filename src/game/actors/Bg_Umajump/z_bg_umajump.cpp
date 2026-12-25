/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Umajump/z_bg_umajump.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the player, which is read as
 * the Actor it is rather than through GET_PLAYER's cast to Player; BgUmajump_StopCutscene's neigh comes on frame 9 in
 * MM3D (6 in mm).
 * func_80919F30 multiplies `(20.0f / scale.y) * Math_SinS(...)`, the divisor's quotient first (mm's
 * `Math_SinS(...) * (20.0f / scale.y)`). BgUmajump_PlayCutscene passes MM3D's extra arguments to
 * CutsceneManager_IsNext (0) and CutsceneManager_Queue (1).
 * BgUmajump_Update, the update slot of the actor's profile (0x65E40C): MM3D clears the model at 0x21C, makes it with
 * func_003B9C2C(actor, play, 0, 1) once the object is loaded, and sets bit 3 of the byte at actor+0x20, which mm's
 * Actor does not have; the meshes are FUN_00334434(actor, play, 0 and 1) where mm's are
 * object_umajump_Colheader_001438 and _001558. It takes play as play2 with mm's alias for it (mm's function has none):
 * play2 goes to every call that takes play whole. FUN_004e983c is mm's DynaPoly_DisableFloorCollision.
 * BgUmajump_Draw (0x44E19C) and func_8091A5A0 (0x44E1D8) are the draw and update it sets, as mm's does: the first draws
 * while bgId is not -1, the second makes the same three tests of params, the event flag and the time.
 */
#include "game/actors/Bg_Umajump/z_bg_umajump.h"

extern "C" {

void BgUmajump_CheckDistance(BgUmajump* self, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;

    if ((self->horse != NULL) && (player != NULL) &&
        (Math3D_Dist2D(self->horse->world.pos.x, self->horse->world.pos.z, player->world.pos.x, player->world.pos.z) <
         1400.0f)) {
        self->actionFunc = BgUmajump_PlayCutscene;
    }
}

void BgUmajump_StopCutscene(BgUmajump* self, PlayState* play) {
    if ((play->csCtx.curFrame > 8) && !self->hasSoundPlayed) {
        self->hasSoundPlayed = true;
        Audio_PlaySfx(NA_SE_EV_KID_HORSE_NEIGH);
    }

    if (play->csCtx.state == CS_STATE_IDLE) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        self->dyna.actor.update = Actor_Noop;
    }
}

void func_80919F30(BgUmajump* self, PlayState* play) {
    if (self->rotationTimer >= 90) {
        self->rotationTimer = 0;
    }

    self->rotationTimer++;
    self->dyna.actor.shape.yOffset =
        (20.0f / self->dyna.actor.scale.y) * Math_SinS((self->rotationTimer / 90.0f) * 0x10000);
}

void BgUmajump_PlayCutscene(BgUmajump* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_89_20);
        self->actionFunc = BgUmajump_StopCutscene;
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

#ifdef NON_MATCHING
// 20 words off, one word longer: the draw function and the object slot are stored in the other order, and the new
// model's pointer goes through a second register before it is stored.
void BgUmajump_Update(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    BgUmajump* self = (BgUmajump*)thisx;

    self->model = NULL;
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->dyna.actor.objectSlot = self->objectSlot;
        self->dyna.actor.draw = BgUmajump_Draw;

        Actor_SetObjectDependency(play2, &self->dyna.actor);
        self->model = func_003B9C2C(&self->dyna.actor, play2, 0, 1);

        if (self->dyna.actor.params == BG_UMAJUMP_TYPE_5) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
                DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, 1));
            }
        } else if (self->dyna.actor.params == BG_UMAJUMP_TYPE_6) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
                DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, 1));
            }
        } else if ((self->dyna.actor.params == BG_UMAJUMP_TYPE_4) || (self->dyna.actor.params == BG_UMAJUMP_TYPE_3)) {
            DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, 1));
        } else {
            DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, 0));
        }

        if (self->dyna.actor.params == BG_UMAJUMP_TYPE_1) {
            self->rotationTimer = 0;
            self->actionFunc = func_80919F30;
            self->dyna.actor.update = func_8091A5A0;
        } else if (self->dyna.actor.params == BG_UMAJUMP_TYPE_3) {
            self->dyna.actor.update = func_8091A5A0;
        } else if ((self->dyna.actor.params == BG_UMAJUMP_TYPE_5) || (self->dyna.actor.params == BG_UMAJUMP_TYPE_6)) {
            if (self->dyna.actor.params == BG_UMAJUMP_TYPE_5) {
                if ((self->dyna.bgId == BGACTOR_NEG_ONE) && CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS)) {
                    DynaPolyActor_LoadMesh(play2, &self->dyna,
                                           (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, 1));
                }
            } else if ((self->dyna.actor.params == BG_UMAJUMP_TYPE_6) && (self->dyna.bgId == BGACTOR_NEG_ONE) &&
                       (!CHECK_WEEKEVENTREG(WEEKEVENTREG_DEFENDED_AGAINST_ALIENS) ||
                        ((gCommonData.save.day == 2) && (gCommonData.save.isNight == true) &&
                         (CURRENT_TIME >= CLOCK_TIME(5, 30)) && (CURRENT_TIME <= CLOCK_TIME(6, 0))))) {
                DynaPolyActor_LoadMesh(play2, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play2, 1));
            }
            FUN_004e983c(play2, &play->colCtx.dyna, self->dyna.bgId);
            self->dyna.actor.update = func_8091A5A0;
        } else if (self->dyna.actor.params == BG_UMAJUMP_TYPE_4) {
            FUN_004e983c(play2, &play->colCtx.dyna, self->dyna.bgId);
            self->dyna.actor.update = Actor_Noop;
        } else {
            self->dyna.actor.update = Actor_Noop;
        }
    }
    self->dyna.actor.unk_020[0] |= 8;
}
#endif
}
