/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tk/z_en_tk.c.
 * func_80AEE9B0. `this` is `self`. func_80AEDDA0, func_80AEE7E0 and func_80AEE86C are static: MM3D inlines them.
 * FUN_0048dd90 is mm's func_80AEEAD4, FUN_004af728 its func_80AED940, FUN_001e0f24 its BgCheck_EntityRaycastFloor3,
 * FUN_00237588 its SurfaceType_GetMaterial and D_00686024 its sAnimationSpeedInfo. MM3D's: when func_80AEE86C is false,
 * an event's textbox 0x140C is closed once it can be advanced, and unk_2CA's 0x4000 is cleared (0x444A6C to 0x444AC4).
 * mm's two unused pad locals in func_80AEE86C are left out. */
#include "game/actors/En_Tk/z_en_tk.h"
#include "grezzo/class_0063d0f4.h"

extern "C" {

static void func_80AEDDA0(EnTk* self, PlayState* play) {
    self->actor.speed = 0.0f;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_2, &self->animIndex);
    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    self->unk_2CA |= 0x80;
    self->actionFunc = FUN_004af728;
}

static s32 func_80AEE7E0(Vec3f* arg0, f32 arg1, Vec3f* arg2, s32 arg3) {
    s32 i;
    s32 ret = true;

    for (i = 0; i < arg3; i++) {
        if (Math_Vec3f_DistXZ(arg0, &arg2[i]) < arg1) {
            ret = false;
            break;
        }
    }
    return ret;
}

static s32 func_80AEE86C(EnTk* self, PlayState* play) {
    static Vec3f D_80AEFA78 = { 0.0f, 20.0f, 32.0f };
    s32 ret = false;
    CollisionPoly* groundPoly;
    s32 bgId;
    Vec3f sp28;

    Lib_Vec3f_TranslateAndRotateY(&self->actor.world.pos, self->actor.shape.rot.y, &D_80AEFA78, &sp28);
    if ((FUN_001e0f24(&play->colCtx, &groundPoly, &bgId, &sp28) != BGCHECK_Y_MIN) &&
        (FUN_00237588(&play->colCtx, groundPoly, bgId) == SURFACE_MATERIAL_SAND) && (self->unk_2D0 == 1) &&
        (self->actor.xyzDistToPlayerSq <= SQ(115.0f)) &&
        func_80AEE7E0(&self->actor.world.pos, 100.0f, self->unk_324, self->unk_36C) &&
        (((self->unk_2CA & 2) && (Math_Vec3f_DistXZ(&self->unk_300, &sp28) >= 100.0f)) || !(self->unk_2CA & 2)) &&
        !Play_InCsMode(play)) {
        Math_Vec3f_Copy(&self->unk_300, &sp28);
        ret = true;
    }
    return ret;
}

void func_80AEE9B0(EnTk* self, PlayState* play) {
    self->unk_30C(self, play);

    FUN_0048dd90(self, play);
    if (Math_Vec3f_DistXZ(&self->actor.world.pos, &self->unk_300) >= 100.0f) {
        self->unk_2CA &= ~2;
    }

    if (func_80AEE86C(self, play)) {
        self->unk_310 = 2;
        func_80AEDDA0(self, play);
    } else if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && (Message_GetCurrentTextId() == 0x140C) &&
               Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->unk_2CA &= ~0x4000;
    }
}
}
