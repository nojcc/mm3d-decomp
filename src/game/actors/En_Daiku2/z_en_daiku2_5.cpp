/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c. In its own unit: the other z_en_daiku2 files have statics.
 * The day is gCommonData.save.day (mm's gSaveContext.save.day), not taken modulo 5.
 * func_80BE65B4 does not match yet (NON_MATCHING). */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

#ifdef NON_MATCHING
// 3 off, same length. The pool is gCommonData, then 1.0f, then the action; the game puts 1.0f first.
void func_80BE65B4(EnDaiku2* self, PlayState* play) {
    switch (gCommonData.save.day - 1) {
        case 0:
            self->unk_28A = 0;
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_64_02)) {
                self->unk_28A = 6;
            }
            EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_8);
            break;

        case 1:
            self->unk_28A = 2;
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_64_04)) {
                self->unk_28A = 7;
            }
            EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_8);
            break;

        case 2:
            self->unk_28A = 4;
            self->unk_264 = 1.0f;
            EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_10);
            break;

        default:
            break;
    }

    self->unk_264 = 1.0f;
    if ((self->switchFlag > SWITCH_FLAG_NONE) && Flags_GetSwitch(play, self->switchFlag)) {
        self->unk_28A = 5;
        if (self->animIndex != ENDAIKU2_ANIM_10) {
            EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_10);
        }
    }

    self->unk_288 = 0;
    self->actionFunc = func_80BE66E4;
}
#endif
}
