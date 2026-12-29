/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zoraegg/z_en_zoraegg.c.
 * func_80B32820, which FUN_0057ac2c (mm's func_80B32928) sets (0x57AFAC). `this` is `self`. MM3D's: the animations are
 * indices, and the skeleton's unk_89 is cleared (0x3EAA64). */
#include "game/actors/En_Zoraegg/z_en_zoraegg.h"

extern "C" {

#ifdef NON_MATCHING
// About 19 words off: the game loads 0 in each branch, and armcc keeps it in a register (0x3EA9DC).
void func_80B32820(EnZoraegg* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->unk_6FC >= 2) {
            self->actionFunc = FUN_00341d24;
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)5, 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)5), ANIMMODE_LOOP, 10.0f);
            self->unk_6FC = 0;
            FUN_004cfab0(&self->skelAnime);
            return;
        }

        FUN_0050f550(&self->skelAnime, (struct AnimationHeader*)0);
        SkelAnime_SetUnk89(&self->skelAnime, 0);
        self->unk_6FC += 1;
        FUN_004cfab0(&self->skelAnime);
    }

    Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));

    if (FUN_004cfac0(&self->skelAnime, 16.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_ZORA_KIDS_SWIM_0);
    }
}
#endif
}
