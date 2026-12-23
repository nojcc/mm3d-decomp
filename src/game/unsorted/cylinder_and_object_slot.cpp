/* armcc 5.04 b82 matched TU. */
/* FUN_00334154 (0x334154): sets up its collider and its object, and is removed before a week event. FUN_00377170
 * (0x377170): sets up its collider and its object, and is removed without the object. Written from the game's code. */
#include "global.h"

typedef struct Unk334154 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCAC];
    /* 0xEA4 */ ColliderCylinder collider;
    /* 0xEFC */ char unk_EFC[0x8];
    /* 0xF04 */ s8 objectSlot;
} Unk334154;

extern "C" {

void FUN_00334154(Unk334154* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, D_0067A120);
    self->actor.update = FUN_00515fc4;
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, 4);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &D_00679FC4);
    self->actor.colChkInfo.mass = 254;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 18.0f);
    self->objectSlot = Object_GetSlot(&play->objectCtx, 167);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
    }
    if (!CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(22, 0x01))) {
        Actor_Kill(&self->actor);
    }
    play->unk_10FCC = &self->actor;
}

void FUN_00377170(Unk334154* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, D_0067A108);
    self->actor.update = FUN_00510dc4;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &D_00679FFC);
    self->actor.colChkInfo.mass = 80;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 24.0f);
    self->objectSlot = Object_GetSlot(&play->objectCtx, 0x132);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
    }
}
}
