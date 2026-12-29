/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gk/z_en_gk.c.
 * FUN_0039a838 is mm's func_80B51B40, with func_80B50710 and func_80B51398 inlined. `this` is `self`. MM3D's: flag 2 is
 * cleared for animation 9 too (0x39A898), unk_C535 is cleared (0x39A8E8), no magic is added (0x39A8F0), the choice
 * comes from Message_GetChoiceIndex (0x39A9A4), the cry is 0x1000552 at the actor's position (0x39AA14), and the
 * animation's end is tested by FUN_0022dc60 at 2/3 speed (0x39AA84). */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

static u16 func_80B50710(EnGk* self) {
    switch (self->unk_31C) {
        case 0xE8E:
            SET_WEEKEVENTREG(WEEKEVENTREG_41_04);
            self->unk_4E4 &= ~0x10;
            self->unk_4E4 |= 1;
            return 0xE8F;

        case 0xE8A:
            return 0xE8B;

        case 0xE8B:
            SET_WEEKEVENTREG(WEEKEVENTREG_41_04);
            self->unk_4E4 |= 0x10;
            self->unk_4E4 |= 1;
            return 0xE8C;

        default:
            return 0;
    }
}

static void func_80B51398(EnGk* self, PlayState* play) {
    s16 endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)D_0067746C[ENGK_ANIM_9].animation);

    if ((self->animIndex == ENGK_ANIM_9) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        self->animIndex = ENGK_ANIM_10;
        FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_10);
    }
}

void FUN_0039a838(EnGk* self, PlayState* play) {
    u8 talkState = Message_GetState(&play->msgCtx);

    if (talkState == TEXT_STATE_DONE) {
        if (Message_ShouldAdvance(play)) {
            if (self->unk_4E4 & 1) {
                self->unk_4E4 &= ~1;
                self->unk_4E4 &= ~4;

                if ((self->animIndex == ENGK_ANIM_10) || (self->animIndex == ENGK_ANIM_9)) {
                    self->unk_4E4 &= ~2;
                }

                if (self->unk_31C == 0xE8F) {
                    play->nextEntrance = ENTRANCE(GORON_RACETRACK, 1);
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    play->transitionType = TRANS_TYPE_FADE_WHITE;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                } else {
                    self->actionFunc = FUN_00359648;
                }
                return;
            }

            self->unk_31C = func_80B50710(self);
            Message_StartTextbox(play, self->unk_31C, &self->actor);
            if (self->unk_31C == 0xE8C) {
                self->unk_4E4 |= 2;
            }
        }
    } else if ((talkState == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        switch (Message_GetChoiceIndex()) {
            case 0:
                Audio_PlaySfx_MessageDecide();
                self->unk_31C = 0xE8E;
                Message_StartTextbox(play, self->unk_31C, &self->actor);
                break;

            case 1:
                Audio_PlaySfx_MessageCancel();
                self->unk_31C = 0xE8A;
                Message_StartTextbox(play, self->unk_31C, &self->actor);
                break;

            default:
                break;
        }
    }

    if (self->unk_4E4 & 2) {
        FUN_00486f04(&self->actor.world.pos, 0x1000552);
        if (self->animIndex != ENGK_ANIM_10) {
            if (self->animIndex != ENGK_ANIM_9) {
                self->animIndex = ENGK_ANIM_9;
                FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_9);
            } else {
                func_80B51398(self, play);
            }
        }
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
