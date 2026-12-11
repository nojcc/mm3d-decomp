/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Baisen/z_en_baisen.c.
 * func_80BE87FC in its own unit: z_en_baisen.cpp calls it from a NON_MATCHING function, and defining it there
 * would inline it. When paramCopy is 0, textIdIndex is 7 if week-event 100's 0x02 is set and 2 otherwise. */
#include "game/actors/En_Baisen/z_en_baisen.h"

extern "C" {

#ifdef NON_MATCHING
// 11 off, same size. this stays in r4 and the 0x900 base in r5; the game keeps this in r5 and the base in r4.
void func_80BE87FC(EnBaisen* self) {
    if (self->paramCopy == 0) {
        self->textIdIndex = CHECK_WEEKEVENTREG(WEEKEVENTREG_100_02) ? 7 : 2;
        EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_2);
        self->unk29E = self->actor.world.rot.y;
    } else {
        EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_0);
    }

    self->actor.textId = sEnBaisenTextIds[self->textIdIndex];
    self->unk29C = 0;
    self->actionFunc = func_80BE887C;
}
#endif
}
