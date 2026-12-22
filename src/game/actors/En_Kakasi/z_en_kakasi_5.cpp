/* armcc 5.04 b82 matched TU. */
/* FUN_0033ae58 (0x33AE58): has the scarecrow rise when the player is near with the scarecrow's song played. Written
 * from the game's code. */
#include "z_en_kakasi.h"

extern "C" {

void FUN_0033ae58(EnKakasi* self, PlayState* play) {
    if ((gCommonData.save.weekEventReg[79] & 8) && self->actor.xzDistToPlayer < self->songSummonDist) {
        if (BREG(1) != 0 || play->msgCtx.ocarinaMode == 13) {
            self->actor.flags &= ~0x8000000;
            play->msgCtx.ocarinaMode = OCARINA_MODE_END;
            FUN_001d8a2c(0);
            self->actionFunc = EnKakasi_SetupRiseOutOfGround;
        }
    }
}
}
