/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Prz/z_en_prz.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: SkelAnime_Update is
 * FUN_004cfab0 and Rand_S16Offset FUN_001f7488, a hit also calls FUN_00512adc(play, &collider.elem, 0), sp38 is
 * declared in the block that uses it, and every call that takes the whole actor gets thisx (mm: &this->actor).
 * func_80A76A1C (static: MM3D inlines it) sets a red opaque colour filter at 160 for 21 frames (mm's 255 for 30),
 * unk_1EE to 75 (mm's 50), and changes animation again to 2. */
#include "game/actors/En_Prz/z_en_prz.h"

extern "C" {

static void func_80A76A1C(EnPrz* self) {
    self->unk_1E8 = 0;
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;

    Actor_PlaySfx(&self->actor, NA_SE_EN_BUBLEWALK_DEAD);

    self->unk_1EE = FUN_001f7488(100, 30);
    self->unk_1FC = 0x4000;

    if (Rand_ZeroOne() < 0.5f) {
        self->unk_1FC = -0x4000;
    }

    self->unk_1FE = self->actor.world.rot.y;
    self->actor.speed = Rand_ZeroFloat(0.5f);
    self->actor.world.rot.y = Rand_CenteredFloat(0x8000);

    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, 0, 21);
    self->unk_1EE = 75;
    EnPrz_ChangeAnim(self, ENPRZ_ANIM_0);
    self->unk_1EA = 7;
    self->actionFunc = func_80A76B14;
    EnPrz_ChangeAnim(self, ENPRZ_ANIM_2);
}

void EnPrz_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnPrz* self = (EnPrz*)thisx;
    s32 sp44 = false;

    if (self->unk_1EA != 7) {
        FUN_004cfab0(&self->skelAnime);
    }

    self->actionFunc(self, play);

    if (self->unk_1EE != 0) {
        self->unk_1EE--;
    }

    if (self->unk_1F2 != 0) {
        self->unk_1F2--;
    }

    Actor_MoveWithGravity(thisx);
    Actor_UpdateBgCheckInfo(play, thisx, 0.0f, 10.0f, 10.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                UPDBGCHECKINFO_FLAG_10);

    if (self->unk_1EA != 7) {
        Math_Vec3s_Copy(&self->actor.shape.rot, &self->actor.world.rot);
    }

    if (self->unk_1EA != 7) {
        if (self->collider.base.acFlags & AC_HIT) {
            Actor_ApplyDamage(thisx);
            FUN_00512adc(play, &self->collider.elem, 0);
            if (self->actor.colChkInfo.health <= 0) {
                sp44 = true;
            }
        }

        if (sp44 || (self->actor.parent == NULL) || (self->actor.parent->colChkInfo.health <= 0)) {
            self->collider.base.acFlags &= ~AC_HIT;
            if (self->unk_1EA != 7) {
                func_80A76A1C(self);
                return;
            }
        }

        Collider_UpdateCylinder(thisx, &self->collider);
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);

        if (self->unk_1C8 != 0) {
            Vec3f sp38;

            Math_Vec3f_Copy(&sp38, &self->unk_1CC);
            self->unk_1C8 = 0;

            sp38.x += Rand_CenteredFloat(20.0f);
            sp38.y += Rand_CenteredFloat(5.0f);
            sp38.z += Rand_CenteredFloat(20.0f);

            EffectSsBubble_Spawn(play, &sp38, 0.0f, 5.0f, 5.0f, Rand_ZeroFloat(0.03f) + 0.07f);
        }
    }
}
}
