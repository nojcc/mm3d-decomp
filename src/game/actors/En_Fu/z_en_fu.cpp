/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fu/z_en_fu.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_809638F8
 * also fades a third colour MM3D keeps after the ambient colour (PlayState.unk_87C6). func_809638F8, func_80963F88,
 * func_80963258 and func_80962EBC are static (MM3D inlines them). D_80964C24 is placed at its address
 * (symbols/data.csv). */
#include "game/actors/En_Fu/z_en_fu.h"

extern "C" {

static s32 D_80964C24 = 0;

static s32 func_809638F8(PlayState* play) {
    s32 ret = true;

    if (play->adjLight1Color[0] > 17) {
        play->adjLight1Color[0] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[0] = 0;
    }

    if (play->adjLight1Color[1] > 17) {
        play->adjLight1Color[1] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[1] = 0;
    }

    if (play->adjLight1Color[2] > 17) {
        play->adjLight1Color[2] -= 17;
        ret = false;
    } else {
        play->adjLight1Color[2] = 0;
    }

    if (play->adjAmbientColor[0] > 17) {
        play->adjAmbientColor[0] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[0] = 0;
    }

    if (play->adjAmbientColor[1] > 17) {
        play->adjAmbientColor[1] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[1] = 0;
    }

    if (play->adjAmbientColor[2] > 17) {
        play->adjAmbientColor[2] -= 17;
        ret = false;
    } else {
        play->adjAmbientColor[2] = 0;
    }

    if (play->unk_87C6[0] > 17) {
        play->unk_87C6[0] -= 17;
        ret = false;
    } else {
        play->unk_87C6[0] = 0;
    }

    if (play->unk_87C6[1] > 17) {
        play->unk_87C6[1] -= 17;
        ret = false;
    } else {
        play->unk_87C6[1] = 0;
    }

    if (play->unk_87C6[2] > 17) {
        play->unk_87C6[2] -= 17;
        ret = false;
    } else {
        play->unk_87C6[2] = 0;
    }
    return ret;
}

static void func_80963F88(EnFu* self, PlayState* play) {
    if (self->unk_542 == 1) {
        Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_HONEY_AND_DARLING_2);
        play->unk_C533 = 0;
    } else if (self->unk_542 == 2) {
        play->unk_C532 = 0;
        Camera_ChangeSetting(play->cameraPtrs[CAM_ID_MAIN], CAM_SET_HONEY_AND_DARLING_2);
    }
}

static void func_80963258(EnFu* self) {
    self->actionFunc = func_8096326C;
}

static void func_80962EBC(EnFu* self, PlayState* play) {
    if (self->unk_542 != 0) {
        if (self->actor.csId != CS_ID_NONE) {
            Camera_ChangeActorCsCamIndex(play->cameraPtrs[CAM_ID_MAIN],
                                         CutsceneManager_GetCutsceneEntry(self->actor.csId)->csCamId);
        }
    }
}

void func_80963350(EnFu* self, PlayState* play) {
    BgFuKaiten* fuKaiten = (BgFuKaiten*)self->actor.child;

    if ((self->unk_54A == 0) &&
        (((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) ||
         ((Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) && (play->msgCtx.stateTimer == 1)))) {
        Message_CloseTextbox(play);
        self->unk_54A = 2;
        D_80964C24 = 1;
    }

    if ((self->unk_54A == 3) && !play->perfectLettersOn) {
        self->unk_54A = 2;
        D_80964C24 = 1;
    }

    if ((fuKaiten->rotationSpeed != 0) || (fuKaiten->bounceSpeed != 0) || (fuKaiten->bounceHeight > 0.0f) ||
        !func_809638F8(play)) {
        Math_SmoothStepToS(&fuKaiten->rotationSpeed, 0, 10, 10, 5);
        Math_SmoothStepToS(&fuKaiten->bounceSpeed, 0, 10, 15, 5);
        Math_SmoothStepToF(&fuKaiten->bounceHeight, 0.0f, 0.1f, 1.0f, 1.0f);
        Math_SmoothStepToF(&fuKaiten->elevation, 0.0f, 0.1f, 1.0f, 1.0f);
        func_80962EBC(self, play);
    } else if (D_80964C24 == 1) {
        D_80964C24 = 0;
        fuKaiten->bounce = 0;
        func_80963F88(self, play);
        play->isOverrideInputOn = true;
        func_80963258(self);
    }
}
}
