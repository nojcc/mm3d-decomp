/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c:
 * EnPamera_HandleDialogue. A unit of its own: it calls func_80BD9938 (z_en_pamera.cpp) out of line, which armcc
 * inlines in one unit. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * func_80BD9C70 also clears play->unk_C535. func_80BD9B4C and func_80BD9C70 are static: MM3D inlines them.
 */
#include "game/actors/En_Pamera/z_en_pamera.h"

extern "C" {

static void func_80BD9C70(EnPamera* self, PlayState* play) {
    play->nextEntrance = ENTRANCE(IKANA_CANYON, 2);
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->transitionType = TRANS_TYPE_70;
    play->unk_C535 = 0;
    gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK;
}

static void func_80BD9B4C(EnPamera* self, PlayState* play) {
    if (Message_ShouldAdvance(play)) {
        switch (self->unk_324) {
            case 0x1587:
                Message_StartTextbox(play, 0x1588, &self->actor);
                self->unk_324 = 0x1588;
                break;

            case 0x1588:
                Message_StartTextbox(play, 0x1589, &self->actor);
                self->unk_324 = 0x1589;
                break;

            case 0x1589:
                Message_StartTextbox(play, 0x158A, &self->actor);
                self->unk_324 = 0x158A;
                break;

            case 0x158A:
                Message_StartTextbox(play, 0x158B, &self->actor);
                self->unk_324 = 0x158B;
                break;

            case 0x158C:
                Message_StartTextbox(play, 0x158D, &self->actor);
                self->unk_324 = 0x158D;
                break;

            case 0x158E:
            case 0x15A8:
                Message_CloseTextbox(play);
                func_80BD9C70(self, play);
                break;

            default:
                break;
        }
    }
}

void EnPamera_HandleDialogue(EnPamera* self, PlayState* play) {
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
        case TEXT_STATE_CHOICE:
            break;

        case TEXT_STATE_EVENT:
            func_80BD9B4C(self, play);
            break;

        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                func_80BD9938(self);
            }
            break;

        default:
            break;
    }
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x71C, 0xB6);
    self->actor.shape.rot.y = self->actor.world.rot.y;
}
}
