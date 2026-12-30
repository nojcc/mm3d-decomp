/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ik/z_en_ik.c: EnIk_SetupWalk, EnIk_TakeOutAxe and EnIk_EndHorizontalAttack (FUN_00444140).
 * MM3D's differences: the animations are indices, EnIk_SetupWalk clears unk_E84, and EnIk_TakeOutAxe tests for the
 * other animation first.
 * FUN_0056b5e0 is mm's EnIk_Idle, with EnIk_SetupWalk inlined: unk_E84 is stored before the action (0x56B700,
 * 0x56B708). MM3D's: it starts the music through FUN_0043f6b4 (0x56B650), sets three flags (0x56B654), makes the hit's
 * effects (0x56B6C0, 0x56B6D0) and resets the play speed (0x56B6DC); invincibilityFrames is 18 (0x56B65C; mm's 12). */
#include "global.h"
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

void EnIk_SetupWalk(EnIk* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)10, -4.0f);
    self->actor.speed = 0.9f;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->unk_E84 = 0;
    self->actionFunc = EnIk_WalkTowardsPlayer;
}

void FUN_0056b5e0(EnIk* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
        SkelAnime_Update(&self->skelAnime);
        if (self->timer == 0) {
            EnIk_CheckActions(self, play);
        }
    } else if (self->colliderCylinder.base.acFlags & AC_HIT) {
        Vec3f hitPos;

        Actor_PlaySfx(&self->actor, 0x10005A2); // mm's NA_SE_EN_IRONNACK_ARMOR_HIT
        FUN_0043f6b4(play, NA_BGM_MINI_BOSS);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE | ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER);
        self->actor.hintId = 0x35; // mm's TATL_HINT_ID_IRON_KNUCKLE
        self->colliderCylinder.base.acFlags &= ~AC_HIT;
        self->invincibilityFrames = 18;
        Vec3f_Set(&hitPos, self->colliderCylinder.elem.acDmgInfo.hitPos.x,
                  self->colliderCylinder.elem.acDmgInfo.hitPos.y, self->colliderCylinder.elem.acDmgInfo.hitPos.z);
        FUN_00516e78(play, &hitPos, &self->actor.world.pos);
        FUN_00512adc(play, &self->colliderCylinder.elem, 1);
        self->skelAnime.unk_3C.playSpeed = 1.0f;
        EnIk_SetupWalk(self);
    }
}

void EnIk_TakeOutAxe(EnIk* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->skelAnime.unk_3C.animation != (struct AnimationHeader*)1) {
            FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)1, (self->drawArmorFlags == 0) ? 1.0f : 1.5f, 0.0f,
                         FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)1), 3, 0.0f);
        } else {
            EnIk_CheckActions(self, play);
        }
    }
}

void FUN_00444140(EnIk* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        EnIk_CheckActions(self, play);
    }
}
}
