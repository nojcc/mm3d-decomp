/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_An/z_en_an.c.
 * EnAn_HandleSch_80B572D4, with func_80B55F8C and EnAn_IsFacingAndNearPlayer inlined. `this` is `self`.
 * FUN_004cfac0 is Animation_OnFrame with a factor on the play speed, 2/3 (0x520834 to 0x520840), and FUN_001f7488 is
 * Rand_S16Offset scaled for 30 frames a second (0x520724). */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

static s32 EnAn_IsFacingAndNearPlayer(EnAn* self) {
    s32 ret = false;

    if (Actor_IsFacingAndNearPlayer(&self->actor, self->unk_3BC ? 150.0f : 100.0f, 0x2800)) {
        ret = true;
    }

    if (DECR(self->unk_386) == 0) {
        self->unk_3BC ^= 1;
        self->unk_386 = FUN_001f7488(60, 60);
    }

    return ret;
}

static s32 func_80B55F8C(PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 ret = false;

    if ((Player_GetMask(play) == PLAYER_MASK_KAFEIS_MASK) &&
        CHECK_WEEKEVENTREG(WEEKEVENTREG_PROMISED_MIDNIGHT_MEETING)) {
        ret = true;
    } else if ((player->transformation == PLAYER_FORM_HUMAN) &&
               CHECK_WEEKEVENTREG(WEEKEVENTREG_PROMISED_MIDNIGHT_MEETING)) {
        ret = true;
    }

    return ret;
}

s32 EnAn_HandleSch_80B572D4(EnAn* self, PlayState* play) {
    switch (self->scheduleResult) {
        case ANJU_SCH_MIDNIGHT_MEETING:
            if (func_80B55F8C(play) && EnAn_IsFacingAndNearPlayer(self)) {
                self->stateFlags |= ENAN_STATE_ENGAGED;
            } else {
                self->stateFlags &= ~ENAN_STATE_ENGAGED;
            }
            break;

        case ANJU_SCH_WAITING_FOR_KAFEI:
            if (EnAn_IsFacingAndNearPlayer(self)) {
                self->stateFlags |= ENAN_STATE_ENGAGED;
            } else {
                self->stateFlags &= ~ENAN_STATE_ENGAGED;
            }
            break;

        case ANJU_SCH_RECEPTIONIST_IDLE:
        case ANJU_SCH_WAITING_CLOSING_TIME:
            if (EnAn_IsFacingAndNearPlayer(self)) {
                self->stateFlags |= ENAN_STATE_ENGAGED;
            } else {
                self->stateFlags &= ~ENAN_STATE_ENGAGED;
            }
            break;

        case ANJU_SCH_SWEEPING:
            if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3) && (self->animIndex == ENAN_ANIM_BROOM_SWEEP)) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_SWEEP);
            }
            break;

        default:
            break;
    }

    return 0;
}
}
