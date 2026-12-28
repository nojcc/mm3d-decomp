/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zoraegg/z_en_zoraegg.c.
 * func_80B32A88 (0x2CF530), FUN_002cf5b0 (mm's func_80B32B10), FUN_0038250c (0x38250C, mm's func_80B32B3C) and
 * func_80B32BB8 (0x38240C), with mm's func_80B31C40 inlined into it. Bodies as mm's but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d, and MM3D's: the bubble, mm's func_80B31D64, is FUN_0026f724 (0x2CF5A0, 0x38245C), and
 * mm's func_80B32928, func_80B32B70 and EnZoraegg_Draw are FUN_0057ac2c, FUN_0030ec4c and FUN_00464170. */
#include "game/actors/En_Zoraegg/z_en_zoraegg.h"

extern "C" {

static void func_80B31C40(EnZoraegg* self, PlayState* play) {
    Actor_MoveWithGravity(&self->actor);
    Math_Vec3f_Copy(&self->actor.focus.pos, &self->actor.world.pos);
    self->actor.focus.pos.y += 10.0f;
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
}

void func_80B32A88(EnZoraegg* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id == 2)) {
        self->unk_6FC = 0;
        self->actionFunc = FUN_0057ac2c;
    }
    FUN_0026f724(&self->actor, play, 13, 0.0f);
}

void FUN_002cf5b0(EnZoraegg* self, PlayState* play) {
    if (CHECK_EVENTINF(EVENTINF_33)) {
        self->actionFunc = func_80B32A88;
    }
}

void FUN_0038250c(EnZoraegg* self, PlayState* play) {
    if (CHECK_EVENTINF(EVENTINF_33)) {
        self->actionFunc = func_80B32A88;
        self->actor.draw = FUN_00464170;
    }
}

void func_80B32BB8(EnZoraegg* self, PlayState* play) {
    func_80B31C40(self, play);
    FUN_0026f724(&self->actor, play, 13, 0.0f);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actionFunc = FUN_0030ec4c;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_457)) {
        Actor_Kill(&self->actor);
    }
}
}
