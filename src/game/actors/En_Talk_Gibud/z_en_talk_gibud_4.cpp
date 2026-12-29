/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.c.
 * EnTalkGibud_Stunned, with four of mm's functions inlined. `this` is `self`. MM3D's: without a damage state in
 * between, it goes on to walk home or to the player (0x483244), the shake timers are 120 and 30 (0x4832E8; mm's 80 and
 * 20), and each change of animation clears unk_89. */
#include "game/actors/En_Talk_Gibud/z_en_talk_gibud.h"

extern "C" {

#ifdef NON_MATCHING
// About 18 words off: the game stores unk_89 in each branch, and armcc merges the stores above them (0x483234).
static void EnTalkGibud_SetupWalkToPlayer(EnTalkGibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_WALK);
    self->actor.speed = 0.4f;

    if (self->actionFunc == EnTalkGibud_AttemptPlayerFreeze) {
        self->headShakeTimer = 120;
    } else {
        self->headShakeTimer = 30;
    }

    self->actionFunc = EnTalkGibud_WalkToPlayer;
}

static void EnTalkGibud_SetupWalkToHome(EnTalkGibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_WALK);
    self->actor.speed = 0.4f;
    self->actionFunc = EnTalkGibud_WalkToHome;
}

static void EnTalkGibud_SetupDead(EnTalkGibud* self) {
    self->skelAnime.unk_89 = 0;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_DEATH);
    self->actor.flags &= ~1;
    Actor_PlaySfx(&self->actor, 0x100054F);
    self->deathTimer = 0;
    self->actionFunc = EnTalkGibud_Dead;
}

static s32 EnTalkGibud_PlayerOutOfRange(EnTalkGibud* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (FUN_004f8534(&player->actor, &self->actor.home.pos) >= 150.0f) {
        return true;
    }

    return false;
}

void EnTalkGibud_Stunned(EnTalkGibud* self, PlayState* play) {
    if (self->actor.colorFilterTimer == 0) {
        if (self->actor.colChkInfo.health == 0) {
            EnTalkGibud_SetupDead(self);
        } else {
            self->unk_3F7 = -1;

            if (EnTalkGibud_PlayerOutOfRange(self, play)) {
                EnTalkGibud_SetupWalkToHome(self);
            } else {
                EnTalkGibud_SetupWalkToPlayer(self);
            }
        }
    }

    if (self->stunTimer != 0) {
        self->stunTimer--;
    }
}
#endif
}
