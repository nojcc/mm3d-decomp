/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * EnTakaraya_Destroy, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * After the week-event clear it frees the skeleton and tails into FUN_001fdb54. */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

void FUN_001fdb54(void* arg);

void EnTakaraya_Destroy(Actor* thisx, PlayState* play) {
    EnTakaraya* self = (EnTakaraya*)thisx;

    Flags_UnsetSwitch(play, 5);
    if (self->unk2AD == 0) {
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_KICKOUT_WAIT);
        gCommonData.timerStates[TIMER_ID_MINIGAME_2] = TIMER_STATE_STOP;
    }
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_BDC);
}
}
