/* armcc 5.04 b82 matched TU. */
/* FUN_00490f24 (0x490F24): turns to its target angle, and once there starts its animation 3 and its action
 * func_80AEE4D0 (En_Tk). Written from the game's code. */
#include "game/actors/En_Tk/z_en_tk.h"

typedef struct Unk490F24 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ void* actionFunc;
    /* 0x288 */ char unk_288[0xA20];
    /* 0xCA8 */ s16 targetYaw;
    /* 0xCAA */ char unk_CAA[0x6];
    /* 0xCB0 */ s32 unk_CB0;
    /* 0xCB4 */ char unk_CB4[0x34];
    /* 0xCE8 */ s16 unk_CE8;
} Unk490F24;

extern "C" {

void FUN_00490f24(Unk490F24* self) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->targetYaw, 2, 0xE38, 0x5B);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (self->actor.shape.rot.y == self->targetYaw) {
        self->unk_CE8 = 2;
        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, 3, &self->unk_CB0);
        self->actionFunc = (void*)func_80AEE4D0;
    }
}
}
