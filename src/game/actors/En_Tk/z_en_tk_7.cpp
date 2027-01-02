/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tk/z_en_tk.c.
 * FUN_002c8bb8 is mm's func_80AED610 and func_80AED544 keeps mm's name; `this` is `self`. MM3D's: the frame test is
 * FUN_004cfac0 with a step of 2/3 (0x2C8BE0) and the end frame is read by SkelAnime_GetEndFrame (0x2C8BD4); with the
 * Captain's Hat the text is 0x13FD from 6:00 to 18:00 and 0x1404 outside it (0x2C8CF4), and both are answered alike
 * (0x2C8E54); of mm's list of texts before the default only 0x13FF to 0x1403 are here (the search at 0x2C8E1C).
 * D_00686024 is mm's sAnimationSpeedInfo and FUN_00370b24 mm's func_80AECB6C. */
#include "game/actors/En_Tk/z_en_tk.h"
#include "grezzo/class_0063d0f4.h"

extern "C" {

static void func_80AED544(EnTk* self, PlayState* play) {
    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_31_10)) {
        Message_StartTextbox(play, 0x13FE, &self->actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_31_10);
    } else if (CURRENT_TIME < CLOCK_TIME(9, 0)) {
        Message_StartTextbox(play, 0x13FF, &self->actor);
    } else if (CURRENT_TIME < CLOCK_TIME(12, 0)) {
        Message_StartTextbox(play, 0x1400, &self->actor);
    } else if (CURRENT_TIME < CLOCK_TIME(15, 0)) {
        Message_StartTextbox(play, 0x1401, &self->actor);
    } else {
        Message_StartTextbox(play, 0x1402, &self->actor);
    }
}

void FUN_002c8bb8(EnTk* self, PlayState* play) {
    if ((self->animIndex == ENTK_ANIM_4) &&
        FUN_004cfac0(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_7, &self->animIndex);
    }

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
            if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer - 0x1555, 0x71C)) {
                if (Player_GetMask(play) == PLAYER_MASK_CAPTAIN) {
                    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_4, &self->animIndex);

                    if ((CURRENT_TIME >= CLOCK_TIME(6, 0)) && (CURRENT_TIME < CLOCK_TIME(18, 0))) {
                        Message_StartTextbox(play, 0x13FD, &self->actor);
                    } else {
                        Message_StartTextbox(play, 0x1404, &self->actor);
                    }
                } else if (CURRENT_DAY != 2) {
                    func_80AED544(self, play);
                } else if (!Flags_GetSwitch(play, ENTK_GET_SWITCH_FLAG(&self->actor))) {
                    Message_StartTextbox(play, 0x1403, &self->actor);
                } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_60_02)) {
                    func_80AED544(self, play);
                } else {
                    Message_StartTextbox(play, 0x1413, &self->actor);
                }
            }
            break;

        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
            break;

        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x13FD:
                    case 0x1404:
                        self->unk_2CA |= 0x10;
                        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_0, &self->animIndex);
                        self->skelAnime.unk_3C.playSpeed = 10.0f;
                        self->actionFunc = FUN_00370b24;
                        break;

                    case 0x13FE:
                        Message_ContinueTextbox(play, 0x13FF);
                        break;

                    case 0x1413:
                        Rupees_ChangeBy(30);
                        SET_WEEKEVENTREG(WEEKEVENTREG_60_02);
                        Message_ContinueTextbox(play, 0x13FF);
                        break;

                    case 0x13FF:
                    case 0x1400:
                    case 0x1401:
                    case 0x1402:
                    case 0x1403:
                    default:
                        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_0, &self->animIndex);
                        self->actionFunc = FUN_00370b24;
                        break;
                }
            }
            break;

        default:
            break;
    }
}
}
