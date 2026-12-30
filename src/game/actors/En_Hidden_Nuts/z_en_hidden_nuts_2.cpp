/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hidden_Nuts/z_en_hidden_nuts.c.
 * func_80BDB978, with func_80BDBA28 inlined. `this` is `self`; FUN_002f71f4 is EnHiddenNuts_ChangeAnim. MM3D's: the
 * frames are tested at 2/3 speed by FUN_004cfac0 (0x37DDA0), and the animation's end by FUN_0022dc60 (0x37DDF8), where
 * mm compares the frame at the start of the function; the loops are compared with 1, mm's 2 (0x37DE18); and
 * EffectSsHahen_SpawnBurst takes -1 for no model (0x37DE78). */
#include "game/actors/En_Hidden_Nuts/z_en_hidden_nuts.h"

extern "C" {

static void func_80BDBA28(EnHiddenNuts* self, PlayState* play) {
    Vec3f sp44;

    FUN_002f71f4(self, ENHIDDENNUTS_ANIM_2);
    self->unk_228 = 0.0f;

    Math_Vec3f_Copy(&sp44, &self->actor.world.pos);
    sp44.y = self->actor.floorHeight + 30.0f;

    EffectSsHahen_SpawnBurst(play, &sp44, 4.0f, 0, 10, 3, 15, HAHEN_OBJECT_DEFAULT, 10, -1);

    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
    self->unk_208 = 1;

    if ((self->path != NULL) && !SubS_CopyPointFromPath(self->path, self->unk_208, &self->unk_20C)) {
        Actor_Kill(&self->actor);
    }

    self->actor.speed = 2.0f;
    self->actor.gravity = -2.0f;
    self->actor.velocity.y = 4.0f;
    self->actor.world.rot.y = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_20C);
    self->unk_21A = 4;
    self->actionFunc = FUN_00574028;
}

void func_80BDB978(EnHiddenNuts* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f) || FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3.0f) ||
        FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_NUT_FAINT);
    }

    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        self->unk_224++;
        if (self->unk_224 > 1) {
            func_80BDBA28(self, play);
        }
    }
}
}
