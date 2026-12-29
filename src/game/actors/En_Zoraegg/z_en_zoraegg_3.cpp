/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zoraegg/z_en_zoraegg.c.
 * FUN_00341d24, mm's func_80B326F4: func_80B32820 sets it, as mm's does. `this` is `self`. The skeleton is updated by
 * FUN_004cfab0 (0x341D34), the animation is number 2, changed by FUN_0046bf8c (0x341D74 to 0x341DA0), and the frame is
 * tested by FUN_004cfac0 at 2/3 speed (0x341E00). */
#include "game/actors/En_Zoraegg/z_en_zoraegg.h"

extern "C" {

void FUN_00341d24(EnZoraegg* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);

    if (Cutscene_IsCueInChannel(play, self->cueType) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id == 3)) {
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)2, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)2), ANIMMODE_ONCE, 5.0f);
        self->unk_6FC = 0;
        self->actionFunc = FUN_0030ee70;
        SET_WEEKEVENTREG(WEEKEVENTREG_19_40);
        self->unk_700 = 2;
        self->unk_702 = 100;
        Actor_PlaySfx(&self->actor, NA_SE_EV_ZORA_KIDS_SWIM_2);
    }

    Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));

    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_ZORA_KIDS_SWIM_1);
    }
}
}
