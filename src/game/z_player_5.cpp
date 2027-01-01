/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_00507e14, mm's Player_CsAnim_PlayLoopNormalAdjustedOnceFinished: 0x48BBF0 calls it where Player_CsAction_19 does.
 * MM3D clears unk_89 (0x507E64) and plays sounds for four animations (0x507E84 to 0x507F8C).
 * FUN_005034ac and FUN_0050b05c are mm's Player_CsAnim_ReplacePlayOnce and Player_CsAnim_ReplacePlayLoop, the seventh
 * and ninth entries of mm's sPlayerCsActionAnimFuncs and of the game's (0x68FD1C, 0x68FD24). The helpers are mm's.
 * MM3D's: they clear skelAnime.unk_89 after the animation starts (0x5034D0, 0x50B080). */
#include "global.h"

extern "C" {

static inline void Player_AnimReplace_PlayOnceSetSpeed(PlayState* play, Player* self, s32 animIndex, s32 movementFlags,
                                                       f32 playSpeed) {
    FUN_00228fcc(&self->skelAnime, play, animIndex, playSpeed);
    SkelAnime_SetUnk89(&self->skelAnime, 0);
    FUN_0021e194(play, self, movementFlags);
}

static inline void Player_AnimReplace_PlayOnce(PlayState* play, Player* self, s32 animIndex, s32 movementFlags) {
    Player_AnimReplace_PlayOnceSetSpeed(play, self, animIndex, movementFlags, PLAYER_ANIM_NORMAL_SPEED);
}

static inline void Player_AnimReplace_PlayLoopSetSpeed(PlayState* play, Player* self, s32 animIndex, s32 movementFlags,
                                                       f32 playSpeed) {
    FUN_00219ac4(&self->skelAnime, play, animIndex, playSpeed);
    SkelAnime_SetUnk89(&self->skelAnime, 0);
    FUN_0021e194(play, self, movementFlags);
}

static inline void Player_AnimReplace_PlayLoop(PlayState* play, Player* self, s32 animIndex, s32 movementFlags) {
    Player_AnimReplace_PlayLoopSetSpeed(play, self, animIndex, movementFlags, PLAYER_ANIM_NORMAL_SPEED);
}

void FUN_005034ac(PlayState* play, Player* self, s32 animIndex) {
    Player_AnimReplace_PlayOnce(play, self, animIndex,
                                ANIM_FLAG_4 | ANIM_FLAG_ENABLE_MOVEMENT | ANIM_FLAG_NOMOVE | ANIM_FLAG_80);
}

void FUN_0050b05c(PlayState* play, Player* self, s32 animIndex) {
    Player_AnimReplace_PlayLoop(play, self, animIndex,
                                ANIM_FLAG_4 | ANIM_FLAG_ENABLE_MOVEMENT | ANIM_FLAG_NOMOVE | ANIM_FLAG_80);
}

#ifdef NON_MATCHING
// 0 words off now that Player_AnimReplace_PlayLoopSetSpeed uses SkelAnime_SetUnk89; still to be placed.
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

    if (self->skelAnime.unk_3C.animation == 408) {
        FUN_002316ec(self, D_0068FD80);
    }
    if (self->skelAnime.unk_3C.animation == 844) {
        if (FUN_0022dc60(&self->skelAnime, 1.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x1000434);
        }
        if (FUN_0022dc60(&self->skelAnime, 12.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100000B);
        }
    }
    if (self->skelAnime.unk_3C.animation == 839) {
        if (FUN_0022dc60(&self->skelAnime, 10.0f, PLAYER_ANIM_ADJUSTED_SPEED) ||
            FUN_0022dc60(&self->skelAnime, 14.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100000B);
        }
    }
    if (self->skelAnime.unk_3C.animation == 532) {
        if (FUN_0022dc60(&self->skelAnime, 14.0f, PLAYER_ANIM_ADJUSTED_SPEED)) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100043A);
        }
    }
}
#endif
}
