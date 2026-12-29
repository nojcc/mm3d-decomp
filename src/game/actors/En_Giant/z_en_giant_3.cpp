/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Giant/z_en_giant.c.
 * EnGiant_ChangeAnimBasedOnCueId and EnGiant_PlayAndUpdateAnimation, with EnGiant_ChangeToStartOrLoopAnimation inlined
 * in both (static here, as the game keeps no copy). `this` is `self`. MM3D's:
 *   - the cues 30 to 34, 36 and 37 are new, and so are the animations from 15 up;
 *   - EnGiant_ChangeAnimBasedOnCueId: cue 2 plays 30 (0x4C61CC) and cue 13 plays 26 (0x4C6304), where mm plays the
 *     walking loop; cue 5 also makes the giant opaque (0x4C61DC); cue 15 plays 17 to 20 by the cue's channel
 *     (0x4C625C), where mm holds the last frame of the raised arms;
 *   - EnGiant_PlayAndUpdateAnimation: the struggling animation is not started again in cue 32 (0x3321B4), and the cues
 *     2, 13 and 15 have cases of their own (0x332280, 0x332298, 0x3323C8). */
#include "game/actors/En_Giant/z_en_giant.h"

extern "C" {

static void EnGiant_ChangeToStartOrLoopAnimation(EnGiant* self, s16 requestedAnimIndex) {
    s16 nextAnimIndex = requestedAnimIndex + 1;

    if (self->animIndex != nextAnimIndex) {
        if (self->animIndex != requestedAnimIndex) {
            EnGiant_ChangeAnim(self, requestedAnimIndex);
        } else {
            EnGiant_ChangeAnim(self, nextAnimIndex);
        }
    }
}

void EnGiant_ChangeAnimBasedOnCueId(EnGiant* self) {
    switch (self->cueId) {
        case GIANT_CUEID_IDLE:
            EnGiant_ChangeAnim(self, GIANT_ANIM_IDLE_LOOP);
            break;

        case GIANT_CUEID_WALKING:
            EnGiant_ChangeAnim(self, 30);
            break;

        case GIANT_CUEID_STRUGGLING:
            EnGiant_ChangeAnim(self, GIANT_ANIM_STRUGGLE_START);
            self->alpha = 255;
            break;

        case GIANT_CUEID_FALLING_OVER:
            EnGiant_ChangeAnim(self, GIANT_ANIM_FALLING_OVER);
            break;

        case GIANT_CUEID_IDLE_FADE_IN:
            EnGiant_ChangeAnim(self, GIANT_ANIM_IDLE_LOOP);
            self->alpha = 0;
            break;

        case GIANT_CUEID_TALKING:
            EnGiant_ChangeAnim(self, GIANT_ANIM_BIG_CALL_START);
            break;

        case GIANT_CUEID_DONE_TALKING:
            EnGiant_ChangeAnim(self, GIANT_ANIM_BIG_CALL_END);
            break;

        case GIANT_CUEID_TEACHING_OATH_TO_ORDER:
            EnGiant_ChangeAnim(self, GIANT_ANIM_SMALL_CALL_START);
            break;

        case GIANT_CUEID_PLAYER_LEARNED_OATH_TO_ORDER:
            EnGiant_ChangeAnim(self, GIANT_ANIM_SMALL_CALL_END);
            break;

        case GIANT_CUEID_UNKNOWN_12:
            EnGiant_ChangeAnim(self, GIANT_ANIM_IDLE_LOOP);
            break;

        case GIANT_CUEID_UNKNOWN_13:
            EnGiant_ChangeAnim(self, 26);
            break;

        case GIANT_CUEID_UNKNOWN_14:
            if (self->animIndex != GIANT_ANIM_WALKING_LOOP) {
                EnGiant_ChangeAnim(self, GIANT_ANIM_WALKING_LOOP);
            }
            break;

        case GIANT_CUEID_HOLDING_UP_MOON_IN_CLOCK_TOWER:
            switch (self->cueType) {
                case CS_CMD_ACTOR_CUE_453:
                    EnGiant_ChangeAnim(self, 17);
                    break;

                case CS_CMD_ACTOR_CUE_454:
                    EnGiant_ChangeAnim(self, 18);
                    break;

                case CS_CMD_ACTOR_CUE_455:
                    EnGiant_ChangeAnim(self, 19);
                    break;

                case CS_CMD_ACTOR_CUE_456:
                    EnGiant_ChangeAnim(self, 20);
                    break;

                default:
                    break;
            }
            break;

        case 30:
            EnGiant_ChangeAnim(self, 15);
            break;

        case 31:
            EnGiant_ChangeAnim(self, 21);
            break;

        case 32:
            EnGiant_ChangeAnim(self, GIANT_ANIM_STRUGGLE_START);
            break;

        case 33:
            EnGiant_ChangeAnim(self, 27);
            break;

        case 34:
            EnGiant_ChangeAnim(self, 28);
            break;

        case 36:
            if ((self->animIndex != 26) && (self->animIndex != GIANT_ANIM_WALKING_LOOP)) {
                EnGiant_ChangeAnim(self, 26);
            }
            break;

        case 37:
            EnGiant_ChangeToStartOrLoopAnimation(self, GIANT_ANIM_LOOK_UP_START);
            break;

        default:
            break;
    }
}

void EnGiant_PlayAndUpdateAnimation(EnGiant* self) {
    if (FUN_004cfab0(&self->skelAnime) &&
        ((self->animIndex != GIANT_ANIM_FALLING_OVER) || (self->cueId != GIANT_CUEID_FALLING_OVER))) {
        if ((self->animIndex != GIANT_ANIM_STRUGGLE_START) || (self->cueId != 32)) {
            EnGiant_ChangeAnim(self, self->animIndex);
        }

        switch (self->cueId) {
            case GIANT_CUEID_WALKING:
                EnGiant_ChangeAnim(self, 29);
                break;

            case GIANT_CUEID_UNKNOWN_13:
            case 36:
                EnGiant_ChangeAnim(self, GIANT_ANIM_WALKING_LOOP);
                break;

            case GIANT_CUEID_LOOKING_UP:
            case 37:
                EnGiant_ChangeToStartOrLoopAnimation(self, GIANT_ANIM_LOOK_UP_START);
                break;

            case GIANT_CUEID_RAISING_ARMS:
                EnGiant_ChangeToStartOrLoopAnimation(self, GIANT_ANIM_RAISED_ARMS_START);
                break;

            case GIANT_CUEID_STRUGGLING:
                EnGiant_ChangeToStartOrLoopAnimation(self, GIANT_ANIM_STRUGGLE_START);
                break;

            case GIANT_CUEID_FALLING_OVER:
                EnGiant_ChangeToStartOrLoopAnimation(self, GIANT_ANIM_FALLING_OVER);
                break;

            case GIANT_CUEID_TALKING:
                EnGiant_ChangeAnim(self, GIANT_ANIM_BIG_CALL_LOOP);
                break;

            case GIANT_CUEID_DONE_TALKING:
            case GIANT_CUEID_PLAYER_LEARNED_OATH_TO_ORDER:
                EnGiant_ChangeAnim(self, GIANT_ANIM_IDLE_LOOP);
                break;

            case GIANT_CUEID_TEACHING_OATH_TO_ORDER:
                EnGiant_ChangeAnim(self, GIANT_ANIM_SMALL_CALL_LOOP);
                break;

            case GIANT_CUEID_HOLDING_UP_MOON_IN_CLOCK_TOWER:
                switch (self->cueType) {
                    case CS_CMD_ACTOR_CUE_453:
                        EnGiant_ChangeAnim(self, 17);
                        break;

                    case CS_CMD_ACTOR_CUE_454:
                        EnGiant_ChangeAnim(self, 18);
                        break;

                    case CS_CMD_ACTOR_CUE_455:
                        EnGiant_ChangeAnim(self, 19);
                        break;

                    case CS_CMD_ACTOR_CUE_456:
                        EnGiant_ChangeAnim(self, 20);
                        break;

                    default:
                        break;
                }
                break;

            case 30:
                EnGiant_ChangeAnim(self, 16);
                break;

            case 31:
            case 32:
                switch (self->cueType) {
                    case CS_CMD_ACTOR_CUE_453:
                        EnGiant_ChangeAnim(self, 22);
                        break;

                    case CS_CMD_ACTOR_CUE_454:
                        EnGiant_ChangeAnim(self, 23);
                        break;

                    case CS_CMD_ACTOR_CUE_455:
                        EnGiant_ChangeAnim(self, 24);
                        break;

                    case CS_CMD_ACTOR_CUE_456:
                        EnGiant_ChangeAnim(self, 25);
                        break;

                    default:
                        break;
                }
                break;

            case 33:
                EnGiant_ChangeAnim(self, 27);
                break;

            case 34:
                EnGiant_ChangeAnim(self, 28);
                break;

            default:
                break;
        }
        FUN_004cfab0(&self->skelAnime);
    }
}
}
