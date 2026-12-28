/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kbt/z_en_kbt.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's ENKBT_ANIM_13, which
 * func_80B3415C's cases 0, 6, 7, 8 and 9 leave playing as they leave ENKBT_ANIM_2.
 * FUN_0039d088 is mm's EnKbt_Update, in the update slot of the profile at 0x67BD64 (named FUN_: other functions
 * share its code shape). */
#include "game/actors/En_Kbt/z_en_kbt.h"

extern "C" {

void func_80B3415C(EnKbt* self) {
    if (self->unk_27C & 2) {
        if (self->unk_284 > 0) {
            self->unk_284--;
        } else {
            self->unk_27F = 0;
            self->unk_282 = 3;
            self->unk_27C &= ~2;
        }
    }

    switch (self->unk_282) {
        case 0:
            if ((self->animIndex != ENKBT_ANIM_2) && (self->animIndex != ENKBT_ANIM_13) &&
                (self->animIndex != ENKBT_ANIM_12)) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_0);
            }
            break;

        case 1:
            EnKbt_ChangeAnim(self, ENKBT_ANIM_2);
            self->unk_282 = 0;
            break;

        case 2:
            if (self->animIndex != ENKBT_ANIM_12) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_3);
            }
            break;

        case 3:
            if (self->animIndex != ENKBT_ANIM_1) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_4);
            }
            break;

        case 10:
            EnKbt_ChangeAnim(self, ENKBT_ANIM_11);
            break;

        case 4:
            EnKbt_ChangeAnim(self, ENKBT_ANIM_2);
            self->unk_282 = 6;
            break;

        case 6:
            if ((self->animIndex != ENKBT_ANIM_2) && (self->animIndex != ENKBT_ANIM_13)) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_5);
            }
            break;

        case 11:
            EnKbt_ChangeAnim(self, ENKBT_ANIM_6);
            break;

        case 7:
            if ((self->animIndex != ENKBT_ANIM_2) && (self->animIndex != ENKBT_ANIM_13)) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_7);
            }
            break;

        case 8:
            if ((self->animIndex != ENKBT_ANIM_2) && (self->animIndex != ENKBT_ANIM_13)) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_8);
            }
            break;

        case 9:
            if ((self->animIndex != ENKBT_ANIM_2) && (self->animIndex != ENKBT_ANIM_13)) {
                EnKbt_ChangeAnim(self, ENKBT_ANIM_9);
            }
            break;

        case 12:
            EnKbt_ChangeAnim(self, ENKBT_ANIM_10);
            break;

        default:
            break;
    }
}

void FUN_0039d088(Actor* thisx, PlayState* play) {
    EnKbt* self = (EnKbt*)thisx;

    self->actionFunc(self, play);
}
}
