/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * func_80B71A58, in its own unit: z_en_rail_skb.cpp inlines its own statics. func_80B71B6C is static because the
 * game inlines it, and it sets unk_3F2 to 15 (mm's 10). The health test is written health > unk_2E8 (mm's
 * unk_2E8 < health). The on-frame tests are FUN_0022dc60 of the end frame and FUN_004cfac0 of frame 3, both with
 * the 2/3 step. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off, same length. The hoisted mov of 15 and the add of the timer's base are swapped.
static void func_80B71B6C(EnRailSkb* self) {
    self->unk_3F2 = 15;
    Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_0);
    self->actionFunc = func_80B71BB8;
}

void func_80B71A58(EnRailSkb* self, PlayState* play) {
    s16 yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_22C->actor.world.pos);

    if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_ATTACK);
        Actor_ChangeAnimationByInfo(&self->skelAnime, &sEnRailSkbAnimationInfo, ENRAILSKB_ANIM_2);
        if (self->unk_22C->actor.colChkInfo.health > self->unk_2E8) {
            self->unk_22C->actor.colChkInfo.health--;
        } else {
            self->unk_22C->actor.colChkInfo.health--;
            func_80B71B6C(self);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 3.0f, 2.0f / 3)) {
        if (self->unk_22C->actor.colChkInfo.health > self->unk_2E8) {
            self->unk_22C->actor.colChkInfo.health--;
        } else {
            self->unk_22C->actor.colChkInfo.health--;
            func_80B71B6C(self);
        }
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, yaw, 1, 0x71C, 0xB6);
    self->actor.world.rot = self->actor.shape.rot;
}
#endif
}
