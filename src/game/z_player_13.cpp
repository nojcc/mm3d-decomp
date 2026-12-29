/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_0022ac64 is mm's func_808477D0 and FUN_0022c284 its Player_Anim_PlayOnce; `this` is `self`. MM3D's:
 * - FUN_0022ac64: a press of A or B speeds the animation up for two calls, kept in lookFlags (0x22AC80 to 0x22ACC0);
 * the buttons come from the player's pad (0x22AC90) and the input is only tested for null; the top speed is a field of
 *   D_0068D59C (0x22ACE4), mm's 2.5; the speed is stored through FUN_004f7144, whose store armlink puts in place of the
 *   call (0x22ACF8).
 * - FUN_0022c284: FUN_00226e64 with no morph frames, inlined: the game keeps that function's parameter in s16 here too
 *   (0x22C298, 0x226E74). It clears skelAnime.unk_89 (0x22C2DC). */
/* FUN_00226e64 and FUN_00231990 (mm's Player_Anim_PlayLoop) are NON_MATCHING: see the comments on them. */
#include "global.h"

extern "C" {

void FUN_0022ac64(PlayState* play, Player* self, Input* input, f32 speedXZ) {
    f32 var_fv0;

    if ((input != NULL) && !(self->lookFlags & PLAYER_LOOK_200000) &&
        CHECK_BTN_ANY(self->pad->buttonsPressed, PAD_A | PAD_B)) {
        self->lookFlags |= PLAYER_LOOK_200000;
        var_fv0 = 1.0f;
    } else if (self->lookFlags & PLAYER_LOOK_200000) {
        self->lookFlags &= ~PLAYER_LOOK_200000;
        var_fv0 = 1.0f;
    } else {
        var_fv0 = 0.5f;
    }

    var_fv0 *= speedXZ;
    var_fv0 = CLAMP(var_fv0, 1.0f, D_0068D59C.unk_148);
    FUN_004f7144(&self->skelAnime, var_fv0);

    PlayerAnimation_Update(play, &self->skelAnime);
}

// FUN_00226e64's body, for the functions that inline it.
static inline void PlayOnceMorph(PlayState* play, Player* self, s32 anim, f32 morphFrames) {
    PlayerAnimation_Change(play, &self->skelAnime, anim, PLAYER_ANIM_NORMAL_SPEED, 0.0f,
                           FUN_00224424(&self->skelAnime, (struct AnimationHeader*)anim), ANIMMODE_ONCE, morphFrames);
    self->skelAnime.unk_89 = 0;
}

void FUN_0022c284(PlayState* play, Player* self, s32 anim) {
    PlayOnceMorph(play, self, anim, 0.0f);
}

#ifdef NON_MATCHING
// 9 words off. With the body written out here it is 2: the mode and the play speed are loaded in the other order
// (0x226E94, 0x226E98).
void FUN_00226e64(PlayState* play, Player* self, s32 anim, f32 morphFrames) {
    PlayOnceMorph(play, self, anim, morphFrames);
}
#endif

#ifdef NON_MATCHING
// The game keeps 0.0f in s16 across the call (0x2319A4), as if it came in as a parameter; a looping FUN_00226e64 would
// give that, but the game shows no such function.
void FUN_00231990(PlayState* play, Player* self, s32 anim) {
    PlayerAnimation_Change(play, &self->skelAnime, anim, PLAYER_ANIM_NORMAL_SPEED, 0.0f,
                           FUN_00224424(&self->skelAnime, (struct AnimationHeader*)anim), ANIMMODE_LOOP, 0.0f);
    self->skelAnime.unk_89 = 0;
}
#endif
}
