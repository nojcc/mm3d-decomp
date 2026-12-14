/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Zob/z_en_zob.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. func_80B9FD24 calls MM3D's EnZob_ChangeAnim, which takes mm's -5.0f morph frames as an argument.
 * func_80BA0C14 adds 133 and 20 (mm's 200 and 30, times 2/3), clamps above 1000 to 1000 (mm: above 999
 * to 999), and stores 0 where mm stores -1. It is FUN_00259368: three copies share its shape.
 * FUN_00576a18 sets its action to that function when cue 515's id is 2.
 */
#include "game/actors/En_Zob/z_en_zob.h"

extern "C" {

void FUN_00382300(EnZob* self, PlayState* play) {
    Message_StartTextbox(play, 0x120C, &self->actor);
    self->actionFunc = func_80BA00BC;
}

void FUN_0030ea58(EnZob* self, PlayState* play) {
    Message_StartTextbox(play, 0x1211, &self->actor);
    self->actionFunc = func_80BA00BC;
}

void func_80B9FD24(EnZob* self, PlayState* play) {
    s32 cueChannel;
    s16 cueId;

    func_80B9F86C(self);

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_500)) {
        self->csIdIndex = -1;
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_500);
        cueId = play->csCtx.actorCues[cueChannel]->id;

        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (cueId) {
                case 1:
                    EnZob_ChangeAnim(self, ENZOB_ANIM_8, ANIMMODE_LOOP, -5.0f);
                    break;

                case 2:
                    EnZob_ChangeAnim(self, ENZOB_ANIM_7, ANIMMODE_LOOP, -5.0f);
                    break;
            }
        }
    }
}

// mm's func_80BA0C14. Named FUN_00259368: three game copies share this code shape.
void FUN_00259368(EnZob* self, PlayState* play) {
    func_80B9F86C(self);

    if (self->unk_312 < 799) {
        self->unk_312 += 133;
    } else {
        self->unk_312 += 20;
    }

    if (self->unk_312 > 1000) {
        self->unk_312 = 1000;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515)) {
        if (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 1) {
            self->actionFunc = FUN_00576a18;
            self->unk_312 = 0;
        }
    } else {
        self->actionFunc = FUN_00576a18;
        self->unk_312 = 0;
    }
}

void FUN_00576a18(EnZob* self, PlayState* play) {
    func_80B9F86C(self);
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_515) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_515)]->id == 2)) {
        self->actionFunc = FUN_00259368;
    }
}
}
