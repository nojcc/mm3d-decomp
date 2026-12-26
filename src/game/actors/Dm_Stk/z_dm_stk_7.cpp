/* armcc 5.04 b82 matched TU. */
/* FUN_00341e58 (0x341E58): floats up and down facing the player, plays its animation 38 at the last one's end, and
 * leaves when it is hit. Written from the game's code. */
#include "global.h"
#include "game/actors/Dm_Stk/z_dm_stk.h"

extern "C" {

void FUN_00341e58(DmStk* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    self->unk_CF2 += 1200;
    f32 bob = Math_SinS(self->unk_CF2) * 10.0f;
    Math_SmoothStepToF(&self->actor.world.pos.y, bob + 160.0f, 0.2f, 1.0f, 0.0001f);
    self->actor.shape.rot.y = self->actor.world.rot.y = Actor_WorldYawTowardActor(&self->actor, &player->actor);
    self->actor.shape.rot.x = self->actor.world.rot.x = 0x1B58;
    if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        self->animIndex = 38;
        DmStk_ChangeAnim(self, play, &self->skelAnime, D_0066A374, 0);
        self->actionFunc = DmStk_ClockTower_Idle;
    }
    if ((self->collider.base.acFlags & AC_HIT) && self->actor.colChkInfo.damageEffect == 15) {
        self->actionFunc = FUN_003422c8;
    }
}
}
