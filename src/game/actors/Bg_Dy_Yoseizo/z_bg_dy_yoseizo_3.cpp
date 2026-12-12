/* NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dy_Yoseizo/z_bg_dy_yoseizo.c.
 * func_80A0B500. `this` is `self`. Its own copy of BgDyYoseizo_Bob, which the game inlines: the matched
 * functions in z_bg_dy_yoseizo.cpp already inline theirs. The upgrade animation plays at 1.5, mm's 1,
 * and the timer is 180, mm's 120. */
#include "game/actors/Bg_Dy_Yoseizo/z_bg_dy_yoseizo.h"

#define GREATFAIRY_ANIM_GIVING_UPGRADE 1
#define ACTOR_EN_DY_EXTRA 0x10D

extern "C" {

#ifdef NON_MATCHING
// 13 off, the game's length. The bob, the 1.5 play speed and the timer of 180 match. The 13 words are the
// spawn's argument setup: the zero, the player position and the 200 are scheduled apart from the game.
static void BgDyYoseizo_Bob(BgDyYoseizo* self, PlayState* play) {
    self->actor.shape.yOffset = Math_SinS(play->gameplayFrames * 2.0f / 3.0f * 1000) * 15.0f;
}

void func_80A0B500(BgDyYoseizo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    BgDyYoseizo_Bob(self, play);

    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_GIVING_UPGRADE], 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_GIVING_UPGRADE]),
                     ANIMMODE_LOOP, 0.0f);
        self->actionFunc = func_80A0B35C;
        self->beam = Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_DY_EXTRA,
                                        player->actor.world.pos.x, player->actor.world.pos.y + 200.0f,
                                        player->actor.world.pos.z, 0, 0, 0, self->actor.params & 0xF);
        self->timer = 180;
    }
}
#endif
}
