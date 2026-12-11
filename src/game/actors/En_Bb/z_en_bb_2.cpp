/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bb/z_en_bb.c.
 * EnBb_WaitForRevive in its own unit: it inlines EnBb_SetupRevive. The attack animation is FUN_00512ba4 index 1,
 * and both flame scales are 0.8 (mm's flameScaleX is 1.0). NON_MATCHING: armcc copies this into r4 at
 * entry and adds the timer base after the push. The game adds it before the push and keeps this in r0. */
#include "game/actors/En_Bb/z_en_bb.h"

extern "C" {

#ifdef NON_MATCHING
// armcc saves this in r4 before the timer decrement. The game adds this+0x500 before the push and keeps this in r0.
void EnBb_WaitForRevive(EnBb* self, PlayState* play) {
    self->timer--;
    if (self->timer == 0) {
        FUN_00512ba4(&self->skelAnime, 1);
        self->actor.draw = EnBb_Draw;
        self->actor.scale.x = 0.0f;
        self->actor.scale.y = 0.015f;
        self->actor.scale.z = 0.0f;
        self->flameScaleX = 0.8f;
        self->flameScaleY = 0.8f;
        self->actor.colChkInfo.health = sEnBbColChkInfoInit.health;
        self->actionFunc = EnBb_Revive;
    }
}
#endif
}
