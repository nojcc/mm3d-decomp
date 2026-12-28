/* armcc 5.04 b82 matched TU. */
/* FUN_004920ac (0x4920AC): updates the monkey's and its prop's animations and offers to talk. FUN_004b0f90
 * (0x4B0F90), mm's EnMnk_MonkeyHanging_ChangeAnim: plays one of the hanging monkey's three animations, on the
 * monkey and on its rope. FUN_004b103c (0x4B103C), mm's EnMnk_MonkeyTiedUp_ChangeAnim: plays one of the tied
 * monkey's nine animations, on the monkey and on its pole. Written from the game's code. */
#include "game/actors/En_Mnk/z_en_mnk.h"

static u8 sMonkeyTiedUpAnimations[] = { 2, 1, 3, 5, 6, 7, 4, 8, 0 };
static u8 sMonkeyTiedUpPoleAnimations[] = { 24, 35, 27, 26, 28, 29, 25, 30, 34 };

extern "C" {

void FUN_004920ac(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    SkelAnime_Update(&self->propSkelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, (struct GameState*)play)) {
        self->actionFunc = FUN_003ebea0;
        self->actor.flags &= ~0x10000;
        return;
    }
    Actor_OfferTalk(&self->actor, play, 150.0f);
}

void FUN_004b0f90(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)D_0067D6FC[0][animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067D6FC[0][animIndex]), animMode,
                 morphFrames);
    u8* anims = D_0067D6FC[1];
    FUN_0046bf8c(&self->propSkelAnime, (struct AnimationHeader*)anims[animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)anims[animIndex]), animMode, morphFrames);
    self->animIndex = animIndex;
}

void FUN_004b103c(EnMnk* self, s32 animIndex, u8 animMode, f32 morphFrames) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sMonkeyTiedUpAnimations[animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sMonkeyTiedUpAnimations[animIndex]), animMode,
                 morphFrames);
    FUN_0046bf8c(&self->propSkelAnime, (struct AnimationHeader*)sMonkeyTiedUpPoleAnimations[animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sMonkeyTiedUpPoleAnimations[animIndex]),
                 animMode, morphFrames);
    switch (animIndex) {
        case 0:
            self->unk_3E0 = 5;
            break;
        case 6:
            self->unk_3E0 = 4;
            break;
        case 3:
        case 8:
            self->unk_3E0 = 6;
            break;
        default:
            self->unk_3E0 = 0;
            break;
    }
    self->animIndex = animIndex;
}
}
