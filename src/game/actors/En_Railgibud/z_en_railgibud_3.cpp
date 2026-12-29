/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.c.
 * EnRailgibud_Damage is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Railgibud/z_en_railgibud.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: skelAnime.unk_89 is set, the walk's speed is scaled by 2/3, and the speed comes back by 0.1, mm's 0.15. 12
// words off: two registers are the other way round (0x401260, 0x4012B0), and where the byte at 0x2D9 is stored
// (0x401380).
static void EnRailgibud_SetupWalkToHome(EnRailgibud* self) {
    SkelAnime_SetUnk89(&self->skelAnime, 0);
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_WALK);
    self->actor.speed = 0.4f * 2.0f / 3.0f;
    self->actionFunc = EnRailgibud_WalkToHome;
}

void EnRailgibud_Damage(EnRailgibud* self, PlayState* play) {
    if (self->actor.speed < 0.0f) {
        self->actor.speed += 0.1f;
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        self->unk_405 = -1;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        if ((self->drawDmgEffTimer > 0) && (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FIRE) &&
            (self->type == EN_RAILGIBUD_TYPE_GIBDO)) {
            self->actor.hintId = TATL_HINT_ID_REDEAD;
            FUN_001fd148(&self->skelAnime);
            ZARInfo* zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
            FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                         (struct AnimationHeader*)-1, self->jointTable, self->morphTable, GIBDO_LIMB_MAX);
            self->type = EN_RAILGIBUD_TYPE_REDEAD;
        }

        EnRailgibud_SetupWalkToHome(self);
    }
}
#endif
}
