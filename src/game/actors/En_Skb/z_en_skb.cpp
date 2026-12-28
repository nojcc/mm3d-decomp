/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Skb/z_en_skb.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: the
 * end-of-animation check is FUN_004cfac0(skel, endFrame, 2/3) where mm's is Animation_OnFrame(skel, endFrame),
 * and gravity is set before shape.rot.x (mm's sets shape.rot.x first). func_809960AC's speed step is
 * 0.05f * 2/3.
 * FUN_002b72f4 and FUN_003d52b4 are two byte-identical copies of mm's func_80995DC4: 0x2B6FF8 sets the first as
 * the action, MM3D's func_80994DA8 (0x2EEDC0) the second.
 * func_80995244 does not change the actor's flags (mm clears two and sets two first), and its default case calls
 * FUN_004a50b4, mm's func_8099504C, out of line (0x45E85C). */
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

void func_80995818(EnSkb* self, PlayState* play) {
    s32 i;

    Math_ApproachF(&self->actor.shape.shadowScale, 25.0f, 1.0f, 2.5f);
    Math_SmoothStepToS(&self->actor.shape.rot.x, 0, 0x10, 0x7D0, 0x64);
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        self->actor.gravity = -2.0f;
        self->actor.shape.rot.x = 0;
        func_80995A30(self);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        self->actor.speed = 0.0f;
        for (i = 0; i < 10; i++) {
            func_809947B0(play, self, &self->actor.world.pos);
        }
    }
}

void func_8099599C(EnSkb* self, PlayState* play) {
    Math_ApproachF(&self->actor.shape.yOffset, -8000.0f, 1.0f, 500.0f);

    if ((play->gameplayFrames % 2) != 0) {
        func_809947B0(play, self, &self->actor.world.pos);
    }

    Math_ApproachF(&self->actor.shape.shadowScale, 0.0f, 1.0f, 2.5f);

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        Actor_Kill(&self->actor);
    }
}

void FUN_002b72f4(EnSkb* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        func_80994DA8(self, play);
    }
}

void FUN_003d52b4(EnSkb* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        func_80994DA8(self, play);
    }
}

// mm's speed step is 0.05f; MM3D scales it by 2/3. The end-of-animation check is FUN_004cfac0, as in the
// functions above.
void func_809960AC(EnSkb* self, PlayState* play) {
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
        s32 i;

        for (i = 0; i < 10; i++) {
            func_809947B0(play, self, &self->actor.world.pos);
        }
        self->actor.speed = 0.0f;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->actor.speed < 0.0f) {
            self->actor.speed += 0.05f * 2.0f / 3.0f;
        }
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 1, 0x9C4, 0);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.x, 0, 0x10, 0x7D0, 0x64);
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->actor.shape.rot.x = 0;
        self->actor.world.rot = self->actor.shape.rot;
        func_80994DA8(self, play);
    }
}

void func_80995244(EnSkb* self, PlayState* play) {
    self->unk_FDA = 0;

    switch (self->unk_FD6) {
        case 9:
            self->actionFunc = FUN_00268d9c;
            break;

        case 10:
            self->actionFunc = FUN_00268ef8;
            break;

        case 11:
            self->actionFunc = FUN_003a77f4;
            break;

        default:
            FUN_004a50b4(self);
            break;
    }
}
}
