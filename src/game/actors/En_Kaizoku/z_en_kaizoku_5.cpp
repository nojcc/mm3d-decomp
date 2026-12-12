/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * SetupRollBack, SetupJump and SetupBlock are in their own unit: z_en_kaizoku.cpp calls them out of line.
 * SetupRollBack copies the yaw before the collider materials; mm copies it last.
 * SetupBlock's lookTimer is 18, mm's 12, and its combat timer is FUN_001f7488, mm's Rand_S16Offset. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

void EnKaizoku_SetupRollBack(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_FLIP);
    self->actor.speed = -8.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    self->bodyCollider.elem.elemMaterial = ELEM_MATERIAL_UNK4;
    self->bodyCollider.base.colMaterial = COL_MATERIAL_NONE;
    self->swordCollider.elem.elemMaterial = ELEM_MATERIAL_UNK4;
    self->action = KAIZOKU_ACTION_ROLL_BACK;
    self->actionFunc = EnKaizoku_RollBack;
}

void EnKaizoku_SetupJump(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_FLIP);
    self->actor.speed = 6.5f;
    self->actor.velocity.y = 15.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_TEKU_JUMP);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->bodyCollider.elem.elemMaterial = ELEM_MATERIAL_UNK4;
    self->bodyCollider.base.colMaterial = COL_MATERIAL_NONE;
    self->swordCollider.elem.elemMaterial = ELEM_MATERIAL_UNK4;
    self->action = KAIZOKU_ACTION_JUMP;
    self->actionFunc = EnKaizoku_Jump;
}

void EnKaizoku_SetupBlock(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ANIM_BLOCK);

    if (self->swordState != 0) {
        self->swordState = -1;
    }
    self->animationsDisabled = false;
    self->actor.speed = 0.0f;
    self->combatTimer = FUN_001f7488(10, 10);
    self->bodyCollider.base.acFlags |= AC_HARD;
    self->lookTimer = 18;
    self->action = KAIZOKU_ACTION_BLOCK;
    self->actionFunc = EnKaizoku_Block;
}
}
