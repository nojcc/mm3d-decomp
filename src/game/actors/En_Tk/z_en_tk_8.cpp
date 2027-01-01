/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tk/z_en_tk.c.
 * FUN_00490f94 is mm's func_80AEDF5C; `this` is `self`, and func_80AEE2A8 and func_80AEE784 are static (MM3D inlines
 * them). MM3D's: the frame test is FUN_004cfac0 with a step of 2/3 (0x490FBC) and the end frame is read by
 * SkelAnime_GetEndFrame (0x490FB0); the two choices test the choice index for the cancel first (0x491204, 0x4912E0);
 * mm's msgMode = MSGMODE_PAUSED is FUN_00606b1c on the message window (0x491318); text 0x1414 only sets the action,
 * without mm's func_80AECA3C (0x491328). FUN_004dffb4 is mm's func_80AEE2C0 and D_00686024 mm's sAnimationSpeedInfo. */
#include "game/actors/En_Tk/z_en_tk.h"
#include "grezzo/class_0063d0f4.h"

extern "C" {

static void func_80AEE2A8(EnTk* self, PlayState* play) {
    self->actionFunc = FUN_004dffb4;
}

static void func_80AEE784(EnTk* self, PlayState* play) {
    self->unk_2D0 = -1;
    self->unk_310 = 1;
    Math_Vec3s_Copy(&self->actor.world.rot, &self->actor.shape.rot);
    FUN_0048dd90(self, play);
    self->actionFunc = func_80AEE9B0;
}

void FUN_00490f94(EnTk* self, PlayState* play) {
    if ((self->animIndex == ENTK_ANIM_4) &&
        FUN_004cfac0(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_7, &self->animIndex);
    }

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
            switch (self->unk_2E6) {
                case 0x1404:
                case 0x1405:
                case 0x140B:
                case 0x140D:
                    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer - 0x1555, 1, 0x71C, 0);
                    self->actor.world.rot.y = self->actor.shape.rot.y;
                    if (!Math_SmoothStepToS(&self->unk_31A, 0, 3, 0x16C, 10) &&
                        !Math_SmoothStepToS(&self->unk_31C, 0, 3, 0x71C, 10) &&
                        (self->actor.shape.rot.y == (s16)(self->actor.yawTowardsPlayer - 0x1555))) {
                        if (self->unk_2E6 == 0x1404) {
                            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_4,
                                                            &self->animIndex);
                        } else {
                            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_2,
                                                            &self->animIndex);
                        }
                        Message_StartTextbox(play, self->unk_2E6, &self->actor);
                    }
                    break;

                case 0x1414:
                    Message_StartTextbox(play, self->unk_2E6, &self->actor);
                    break;

                default:
                    break;
            }
            break;

        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        default:
            break;

        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1404:
                        self->unk_2CA |= 0x1000;
                        FUN_004eed10(self, play);
                        break;

                    case 0x1405:
                        Message_ContinueTextbox(play, 0x1406);
                        break;

                    case 0x1406:
                        Message_ContinueTextbox(play, 0x1407);
                        break;

                    case 0x1407:
                        if (Message_GetChoiceIndex() != 0) {
                            Audio_PlaySfx_MessageCancel();
                            Message_ContinueTextbox(play, 0x1408);
                        } else {
                            Audio_PlaySfx_MessageDecide();
                            Message_ContinueTextbox(play, 0x1409);
                        }
                        break;

                    case 0x1408:
                        Message_ContinueTextbox(play, 0x1407);
                        break;

                    case 0x1409:
                        Message_ContinueTextbox(play, 0x140A);
                        break;

                    case 0x140A:
                        SET_WEEKEVENTREG(WEEKEVENTREG_52_80);
                        FALLTHROUGH;
                    case 0x140B:
                        func_80AEE784(self, play);
                        break;

                    case 0x140D:
                        self->unk_2CA |= 2;
                        if (Message_GetChoiceIndex() != 0) {
                            Audio_PlaySfx_MessageCancel();
                            Message_ContinueTextbox(play, 0x140E);
                        } else {
                            Audio_PlaySfx_MessageDecide();
                            FUN_00606b1c(MessageMgr_Get()->window, 1);
                            func_80AEE2A8(self, play);
                        }
                        break;

                    case 0x140E:
                    case 0x140F:
                    case 0x1410:
                        func_80AEE784(self, play);
                        break;

                    case 0x1414:
                        self->actionFunc = func_80AECA90;
                        break;

                    default:
                        break;
                }
            }
            break;
    }
}
}
