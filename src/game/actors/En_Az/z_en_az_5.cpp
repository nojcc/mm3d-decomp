/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Az/z_en_az.c.
 * func_80A97E48 is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Az/z_en_az.h"

extern "C" {

#ifdef NON_MATCHING
// func_80A97EAC is inlined. MM3D's: unk_89 of the skeleton is set, and so is the actor's minimap flag. 4 words off: the
// registers of three addresses (0x3BCB6C).
static void func_80A97EAC(EnAz* self, PlayState* play) {
    FUN_003b8bec(play, &self->actor.world.pos, &self->actor, &self->unk_300, play->setupPathList,
                 self->actor.params & 0xFF, 0, 0, 1, 0);
    self->unk_36C = 8.0f;
    self->actor.speed = 8.0f;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 6.0f;
    self->skelAnime.unk_89 = 1;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_0067031C, 2, &self->animIndex);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    self->actor.bgCheckFlags &= ~(BGCHECKFLAG_GROUND | BGCHECKFLAG_WATER);
    self->unk_374 |= 0x1000;
    self->unk_3C2 = 0;
    self->unk_3C4 = 0;
    self->actionFunc = FUN_002a7490;
    self->actor.flags |= ACTOR_FLAG_MINIMAP_ICON_ENABLED;
}

void func_80A97E48(EnAz* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (play->interfaceCtx.minigameState >= 8) {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        func_80A97EAC(self, play);
    }
    Actor_MoveWithGravity(&self->actor);
    FUN_004cfab0(&self->skelAnime);
}
#endif
}
