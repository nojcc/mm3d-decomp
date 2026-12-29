/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * EnHorse_CsJumpInit is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the root joint's height is kept in unk_F30, unk_F28 marks the jump, and nothing rumbles. Both arms of the
// sound are equal in mm too. About 15 words off: the game keeps the actor +0xC00 in a
// register (0x32CF28).
static void EnHorse_CsPlayHighJumpAnim(EnHorse* self, PlayState* play) {
    f32 curFrame;

    self->animIndex = ENHORSE_ANIM_HIGH_JUMP;
    curFrame = FUN_004d19ec(&self->skelAnime);
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, curFrame,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE, -3.0f);
    CopyF32(&self->jumpStartY, &self->actor.world.pos.y);
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->postDrawFunc = NULL;

    self->unk_F28 |= 7;

    self->stateFlags |= 8;
    if (self->type == HORSE_TYPE_2) {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100026E);
    } else {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100026E);
    }
}

static void EnHorse_CsSetAnimHighJump(EnHorse* self, PlayState* play) {
    CopyF32(&self->unk_F30, &FUN_00239320(self->skelAnime.model, 1)->mf[1][3]);
    SkelAnime_SetCurFrame(&self->skelAnime, 0.0f);
    EnHorse_CsPlayHighJumpAnim(self, play);
}

void EnHorse_CsJumpInit(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    EnHorse_CsSetAnimHighJump(self, play);
    self->cutsceneAction = 2;
    self->cutsceneFlags &= ~1;
}
#endif
}
