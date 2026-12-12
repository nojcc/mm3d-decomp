/* NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zov/z_en_zov.c.
 * func_80BD1764. `this` is `self`. In its own unit so the matched func_80BD187C keeps calling it.
 * The skeleton update is FUN_004cfab0, and only the head-angle case updates a second time. Every
 * change loops. Indices 1, 6 and 15 go to 15 with no morph, and 3, 7 and 14 go to 14 with no morph;
 * mm morphs those to 6 and 7 by 5. The second update and the bit clear are the game's. */
#include "game/actors/En_Zov/z_en_zov.h"

extern "C" {

#ifdef NON_MATCHING
// 13 off once linked, the game's length. The jump table is the game's. The 13 words are the morph-5
// calls: the game sets the animation index before the mode, and this sets the mode first.
void func_80BD1764(EnZov* self) {
    if (FUN_004cfab0(&self->skelAnime)) {
        switch (self->animIndex) {
            case LULU_ANIM_PUT_HANDS_DOWN:
            case LULU_ANIM_PUT_HANDS_DOWN_2:
            case 15:
                EnZov_ChangeAnim(self, 15, ANIMMODE_LOOP, 0.0f);
                break;

            case LULU_ANIM_LOOK_AROUND:
            case LULU_ANIM_LOOK_AROUND_2:
            case LULU_ANIM_MAX:
                EnZov_ChangeAnim(self, LULU_ANIM_MAX, ANIMMODE_LOOP, 0.0f);
                break;

            case LULU_ANIM_ANGLE_HEAD:
                EnZov_ChangeAnim(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP, 0.0f);
                FUN_004cfab0(&self->skelAnime);
                break;

            case LULU_ANIM_SING_START:
                EnZov_ChangeAnim(self, LULU_ANIM_SING_LOOP, ANIMMODE_LOOP, 5.0f);
                break;

            case LULU_ANIM_LOOK_FORWARDS_AND_LEFT:
                EnZov_ChangeAnim(self, LULU_ANIM_LOOK_LEFT_LOOP, ANIMMODE_LOOP, 5.0f);
                break;

            case LULU_ANIM_TURN_AND_WALK:
                EnZov_ChangeAnim(self, LULU_ANIM_WALK_LOOP, ANIMMODE_LOOP, 5.0f);
                break;

            default:
                EnZov_ChangeAnim(self, LULU_ANIM_LOOK_DOWN, ANIMMODE_LOOP, 5.0f);
                self->unk_320 &= ~1;
                break;
        }
    }
}
#endif
}
