/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * func_80C1FF88, in its own unit because it calls func_80C1FF30 and func_80C1FE30 out of line, which
 * z_en_hint_skb.cpp's functions inline. func_80C2003C and func_80C21414 are static: MM3D inlines them. Body as mm's
 * but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: the frame checks are
 * FUN_004cfac0(skel, frame, 2/3) where mm's are Animation_OnFrame, func_80C2003C changes to the skeleton's index 3
 * (gStalchildAttackAnim) where mm passes the animation, and MM3D's unk_FE4 is set on frame 3, with the attack sound,
 * and cleared on frame 6; the end-of-animation check is only made on the frames that are neither. NON_MATCHING.
 */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

// Not in the header: z_en_hint_skb.cpp has static copies of these, which its functions inline.
void func_80C1FE30(EnHintSkb* self); // 0x45A218
void func_80C1FF30(EnHintSkb* self); // 0x49DD5C

static void func_80C2003C(EnHintSkb* self) {
    FUN_0046bf8c(&self->skelAnime, STALCHILD_ANIM_ATTACK, -0.4f, self->skelAnime.unk_3C.curFrame - 1.0f, 0.0f,
                 ANIMMODE_ONCE_INTERP, 0.0f);
    self->collider.base.atFlags &= ~AT_BOUNCED;
    self->actionFunc = FUN_003cfa74;
}

static s32 func_80C21414(EnHintSkb* self) {
    if (Actor_IsFacingPlayer(&self->actor, 0x11C7) && (self->actor.xzDistToPlayer < 60.0f)) {
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
// 19 words off: the game keeps skelAnime + 0x3C in r5 for curFrame and endFrame (a hoisted skelAnime base); the rest
// is the registers that shifts.
void func_80C1FF88(EnHintSkb* self, PlayState* play) {
    if (self->collider.base.atFlags & AT_BOUNCED) {
        self->collider.base.atFlags &= ~(AT_BOUNCED | AT_HIT);
        func_80C2003C(self);
    }

    if (FUN_004cfac0(&self->skelAnime, 3.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_ATTACK);
        self->unk_FE4 = 1;
    } else if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3)) {
        self->unk_FE4 = 0;
    } else if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
        if (func_80C21414(self) && (Player_GetMask(play) != PLAYER_MASK_CAPTAIN)) {
            func_80C1FF30(self);
        } else {
            func_80C1FE30(self);
        }
    }
}
#endif
}
