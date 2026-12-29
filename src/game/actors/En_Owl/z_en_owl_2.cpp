/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Owl/z_en_owl.c.
 * func_8095ABF0, with func_8095AAD0 and func_8095AA70 inlined. `this` is `self`; FUN_002d0b9c is mm's func_8095C1C8 and
 * FUN_003c1a0c its func_8095C484. MM3D's: the fanfare is stopped over 20 frames (0x5450F8), the animation is number 3
 * (0x545118), and
 * func_8095AA70 also sets the shadow's scale to 36 (0x545148). */
#include "game/actors/En_Owl/z_en_owl.h"
#include "z3Daudio.h"
#include "sound/seq_player_mgr.h"

extern "C" {

static void func_8095AA70(EnOwl* self) {
    FUN_004b9d20(self, FUN_002d0b9c, FUN_003c1a0c, &self->skelAnimeFlying, (struct AnimationHeader*)3, 0.0f);
    self->actor.shape.shadowScale = 36.0f;
    self->eyeTexIndex = 0;
    self->blinkTimer = FUN_001f7488(60, 60);
}

static void func_8095AAD0(EnOwl* self, PlayState* play) {
    s32 switchFlag = ENOWL_GET_SWITCH_FLAG(&self->actor);

    if (switchFlag < ENOWL_SWITCH_FLAG_NONE) {
        Flags_SetSwitch(play, switchFlag);
    }

    func_8095AA70(self);
}

void func_8095ABF0(EnOwl* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_FANFARE, 20, 1);
        func_8095AAD0(self, play);
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    }
}
}
