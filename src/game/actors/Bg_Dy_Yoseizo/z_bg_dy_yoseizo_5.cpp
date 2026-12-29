/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dy_Yoseizo/z_bg_dy_yoseizo.c.
 * func_80A0B290. `this` is `self`. MM3D's: the bobbing takes 2/3 of the frame count (0x332538 to 0x33255C), and at
 * frame 866 of the cutscene named at 0x621FC4 it plays a sound (0x332604 to 0x33264C). */
#include "game/actors/Bg_Dy_Yoseizo/z_bg_dy_yoseizo.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: the game compares the cutscene's frame another way (0x332630).
static void BgDyYoseizo_Bob(BgDyYoseizo* self, PlayState* play) {
    self->actor.shape.yOffset = Math_SinS(play->gameplayFrames * 2.0f / 3.0f * 1000) * 15.0f;
}

void func_80A0B290(BgDyYoseizo* self, PlayState* play) {
    s32 csId;

    BgDyYoseizo_Bob(self, play);
    SkelAnime_Update(&self->skelAnime);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id == 7)) {
        FUN_0046bf8c(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_LAYING_DOWN], 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_LAYING_DOWN]), ANIMMODE_LOOP,
                     -10.0f);
        self->actionFunc = func_80A0B184;
        self->mouthIndex = 0;
    }

    csId = FUN_001b2468(D_00621FC4, play);
    if ((CutsceneManager_GetCurrentCsId() == csId) && (csId != CS_ID_NONE) && (play->csCtx.curFrame == 866)) {
        Audio_PlaySfx(0x100043D);
    }
}
#endif
}
