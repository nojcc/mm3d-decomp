/* armcc 5.04 b82 matched TU. */
/* FUN_00375060 (0x375060): turns the limbs 6 and 7 back and forth by the animation's frame, while the actor is alive.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk375060 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} Unk375060;

extern "C" {

s32 FUN_00375060(PlayState* play, s32 limbIndex, MtxF* mtx, Unk375060* self) {
    if (self->actor.colChkInfo.health != 0) {
        if (limbIndex == 6) {
            s16 yaw = Math_SinF(FUN_004d19ec(&self->skelAnime) * (M_PIf / 4)) * 3072.0f;

            FUN_00226120(mtx, 1, BINANG_TO_RAD(yaw));
        } else if (limbIndex == 7) {
            s16 yaw = Math_SinF((FUN_004d19ec(&self->skelAnime) + 2.5f) * (M_PIf / 4)) * 5120.0f;

            FUN_00226120(mtx, 1, BINANG_TO_RAD(yaw));
        }
    }
    return false;
}
}
