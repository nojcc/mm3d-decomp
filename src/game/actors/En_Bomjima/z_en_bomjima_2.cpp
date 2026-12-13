/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjima/z_en_bomjima.c:
 * func_80BFFBC4. Its own file so the statics in z_en_bomjima.cpp stay inlined.
 * MM3D's: the hands-on-hips change is FUN_0022dc60 of animEndFrame at 2/3, the dazed timer is 8 rather than
 * Rand_S16Offset(5, 5), and the transition also clears play->unk_C535.
 */
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

void func_80BFFBC4(EnBomjima* self, PlayState* play) {
    if ((self->animIndex != ENBOMJIMA_ANIM_HANDS_ON_HIPS) &&
        FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        EnBomjima_ChangeAnim(self, ENBOMJIMA_ANIM_HANDS_ON_HIPS, 1.0f);
    }

    if ((play->D_80C009F4 != 0) && (self->unk_2C2 == 0)) {
        self->unk_2C2 = 8;
    } else if (self->unk_2C2 == 1) {
        self->unk_2DC = -10000;
    }

    Math_SmoothStepToS(&self->unk_290, self->unk_2DC, 1, 0x1388, 0);
    if (play->D_80C009F0 >= 104) {
        play->D_80C009F0 = 0;
        Message_CloseTextbox(play);
        play->nextEntrance = Entrance_CreateFromSpawn(6);
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;
        play->transitionType = TRANS_TYPE_86;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
        CutsceneManager_Stop(self->csIdList[1]);
    }
}
}
