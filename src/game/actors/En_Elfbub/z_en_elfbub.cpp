/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elfbub/z_en_elfbub.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edit: EnElfbub_Init
 * makes the bubble's model with FUN_001f4fec(actor, play, &model, 0, NULL) after spawning the fairy; it is
 * NON_MATCHING. EnElfbub_Idle sets popTimer to 9 (mm's 6, one and a half times as long) and
 * calls FUN_002130a4 where mm calls CollisionCheck_SetOC.
 * FUN_003cd6b0 (mm's EnElfbub_Destroy) also frees MM3D's model (0x3CD6C8). */
#include "game/actors/En_Elfbub/z_en_elfbub.h"

extern "C" {

#ifdef NON_MATCHING
// 20 words off: the game builds the hint id, the action and the mass in r1 and stores them after setting up the next
// call's arguments; armcc uses r0 and stores them first. It also reads params into ip for the fairy's.
void EnElfbub_Init(Actor* thisx, PlayState* play) {
    EnElfbub* self = (EnElfbub*)thisx;
    Actor* childActor;

    if (Flags_GetSwitch(play, ENELFBUB_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
        return;
    }

    ActorShape_Init(&self->actor.shape, 16.0f, ActorShadow_DrawCircle, 0.2f);
    self->actor.hintId = TATL_HINT_ID_IGOS_DU_IKANA;
    Actor_SetScale(&self->actor, 1.25f);

    self->actionFunc = EnElfbub_Idle;
    self->zRot = Rand_CenteredFloat(0x10000);
    self->zRotDelta = 1000;
    self->xScale = 0.08f;

    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sEnElfbubCylinderInit);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;

    childActor = Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_ELFORG, self->actor.world.pos.x,
                                    self->actor.world.pos.y + 12.0f, self->actor.world.pos.z, self->actor.world.rot.x,
                                    self->actor.world.rot.y, self->actor.world.rot.z,
                                    STRAY_FAIRY_PARAMS(ENELFBUB_GET_SWITCH_FLAG(&self->actor),
                                                       STRAY_FAIRY_AREA_CLOCK_TOWN, STRAY_FAIRY_TYPE_BUBBLE));
    if (childActor != NULL) {
        childActor->parent = &self->actor;
    }

    FUN_001f4fec(&self->actor, play, &self->model, 0, NULL);
    self->oscillationAngle = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
}
#endif

void EnElfbub_Idle(EnElfbub* self, PlayState* play) {
    self->zRot += self->zRotDelta;
    self->actor.world.pos.y += Math_SinS(self->oscillationAngle);
    self->oscillationAngle += 0x200;

    if ((self->collider.base.acFlags & AC_HIT) || (self->collider.base.ocFlags1 & OC1_HIT)) {
        self->actionFunc = EnElfbub_Pop;
        self->popTimer = 9;
        return;
    }

    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}

void FUN_003cd6b0(Actor* thisx, PlayState* play) {
    EnElfbub* self = (EnElfbub*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
