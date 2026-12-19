/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.c.
 * EnTalkGibud_Idle in its own unit so it does not reschedule FUN_00483338. The freeze setup also clears
 * skelAnime.unk_89, and the animation change is Actor_ChangeAnimationByInfo2. func_800B715C is FUN_004e04f4. */
#include "game/actors/En_Talk_Gibud/z_en_talk_gibud.h"

extern "C" {

#ifdef NON_MATCHING
// One short, 14 off. The zero is hoisted to the entry and reused for skelAnime.unk_89; the game materialises it inside
// the if and again for the two turns.
void EnTalkGibud_Idle(EnTalkGibud* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer <= 150.0f) && FUN_004e04f4(play)) {
        self->skelAnime.unk_89 = 0;
        Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnTalkGibudAnimationInfo, EN_TALK_GIBUD_ANIM_IDLE);
        self->actionFunc = EnTalkGibud_AttemptPlayerFreeze;
    }

    Math_SmoothStepToS(&self->headRot.y, 0, 1, 0x64, 0);
    Math_SmoothStepToS(&self->torsoRot.y, 0, 1, 0x64, 0);
}
#endif
}
