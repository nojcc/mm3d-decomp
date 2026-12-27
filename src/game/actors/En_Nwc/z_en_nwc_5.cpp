/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Nwc/z_en_nwc.c.
 * EnNwc_ChangeState. `this` is `self`; `home.rot.z * 0x3000 & 0xFFFF` is mm's line. MM3D's: each chick has its own
 * skeleton, whose animation changes in every state but turning (0x26BC70, 0x26BCF4, 0x26BD58, 0x26BDB4); the first
 * timer is 15, mm's 10 (0x26BCA4); and the random timers are mm's times 3.0f and 0.5f (0x26BCC0, 0x26BD38, 0x26BE0C).
 */
#include "game/actors/En_Nwc/z_en_nwc.h"

extern "C" {

void EnNwc_ChangeState(EnNwc* self, s16 newState) {
    self->actor.speed = 0.0f;
    switch (newState) {
        case NWC_STATE_CHECK_BREMAN:
            FUN_005a9350(&self->skelAnime, 2, ANIMMODE_LOOP, 0.0f, FUN_0060a69c(&self->skelAnime, 2), 0.0f, 1.0f,
                         -2.0f);
            self->stateTimer = 15;
            self->actionFunc = FUN_00588fc8;
            break;

        case NWC_STATE_TURNING:
            self->stateTimer = (Rand_ZeroFloat(20.0f) + 15.0f) * 3.0f * 0.5f;
            self->actionFunc = EnNwc_Turn;
            self->fallingRotY = TRUNCF_BINANG(Rand_CenteredFloat(0x10000));
            break;

        case NWC_STATE_HOPPING_FORWARD:
            FUN_005a9350(&self->skelAnime, 3, ANIMMODE_LOOP, 0.0f, FUN_0060a69c(&self->skelAnime, 3), 0.0f, 1.0f,
                         -2.0f);
            self->stateTimer = (Rand_ZeroFloat(20.0f) + 15.0f) * 3.0f * 0.5f;
            self->actionFunc = FUN_0058ea60;
            break;

        case NWC_STATE_FOLLOWING:
            FUN_005a9350(&self->skelAnime, 0, ANIMMODE_LOOP, 0.0f, FUN_0060a69c(&self->skelAnime, 0), 0.0f, 1.0f,
                         -2.0f);
            self->actionFunc = FUN_002583f0;
            self->transformTimer = 0;
            self->randomRot = TRUNCF_BINANG(Rand_CenteredFloat(0x2710));
            break;

        case NWC_STATE_RUNNING:
            FUN_005a9350(&self->skelAnime, 1, ANIMMODE_LOOP, 0.0f, FUN_0060a69c(&self->skelAnime, 1), 0.0f, 1.0f,
                         -2.0f);
            self->actor.world.rot.y = self->actor.home.rot.z * 0x3000 & 0xFFFF;
            self->actor.shape.rot.y = self->actor.world.rot.y;
            self->stateTimer = (Rand_ZeroFloat(40.0f) + 120.0f) * 3.0f * 0.5f;
            self->actionFunc = FUN_002ac9c0;
            break;

        default:
            break;
    }

    self->state = newState;
}
}
