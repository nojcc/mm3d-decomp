/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_00507e14, mm's Player_CsAnim_PlayLoopNormalAdjustedOnceFinished: 0x48BBF0 calls it where Player_CsAction_19 does.
 * MM3D clears unk_89 (0x507E64) and plays sounds for four animations (0x507E84 to 0x507F8C). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the zero for unk_89 is in the other register (0x507E60).
static inline void Player_AnimReplace_PlayLoopSetSpeed(PlayState* play, Player* self, s32 animIndex, s32 movementFlags,
                                                       f32 playSpeed) {
    FUN_00219ac4(&self->skelAnime, play, animIndex, playSpeed);
    self->skelAnime.unk_89 = 0;
    FUN_0021e194(play, self, movementFlags);
}

static inline void Player_AnimReplace_PlayLoopAdjusted(PlayState* play, Player* self, s32 animIndex,
                                                       s32 movementFlags) {
    Player_AnimReplace_PlayLoopSetSpeed(play, self, animIndex, movementFlags, PLAYER_ANIM_ADJUSTED_SPEED);
}

static inline void Player_AnimReplace_PlayLoopNormalAdjusted(PlayState* play, Player* self, s32 animIndex) {
    Player_AnimReplace_PlayLoopAdjusted(play, self, animIndex, 0x1C);
}

void FUN_00507e14(PlayState* play, Player* self, s32 animIndex) {
    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        Player_AnimReplace_PlayLoopNormalAdjusted(play, self, animIndex);
        self->av2.actionVar2 = 1;
    }

    if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)408) {
        FUN_002316ec(self, D_0068FD80);
    }
    if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)844) {
        if (FUN_0022dc60(&self->skelAnime, 1.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x1000434);
        }
        if (FUN_0022dc60(&self->skelAnime, 12.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100000B);
        }
    }
    if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)839) {
        if (FUN_0022dc60(&self->skelAnime, 10.0f, PLAYER_ANIM_ADJUSTED_SPEED) ||
            FUN_0022dc60(&self->skelAnime, 14.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100000B);
        }
    }
    if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)532) {
        if (FUN_0022dc60(&self->skelAnime, 14.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100043A);
        }
    }
}
#endif
}
