/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sth2/z_en_sth2.c.
 * EnSth2_Init. `this` is `self`.
 * FUN_003d5704 is mm's EnSth2_UpdateActionFunc: the profile's update (0x3D570C) stores it to actor.update
 * (0x3D58AC), as mm's EnSth2_Update does (named FUN_: other functions share its code shape). */
#include "game/actors/En_Sth2/z_en_sth2.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off, same length. The flag or keeps the flags in r0 and the action pointer in r1; the game ors into r1
// and loads the action into r0. Setting the action first went to 5.
void EnSth2_Init(Actor* thisx, PlayState* play) {
    EnSth2* self = (EnSth2*)thisx;

    self->objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_STH);
    Actor_SetScale(&self->actor, 0.01f);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 36.0f);
    self->unused = 0;

    if (play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON) {
        self->actor.flags |= (ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_DRAW_CULLING_DISABLED);
        self->actionFunc = EnSth2_UpdateSkelAnime;
    } else {
        Actor_Kill(&self->actor);
    }
}
#endif

void FUN_003d5704(Actor* thisx, PlayState* play) {
    EnSth2* self = (EnSth2*)thisx;

    self->actionFunc(self, play);
}
}
