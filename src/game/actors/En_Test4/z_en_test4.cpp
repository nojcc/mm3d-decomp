/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test4/z_en_test4.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d; CURRENT_TIME is without the
 * `(void)0,` (include/z3Dsave.h).
 * EnTest4_GetBellTimeAndShrinkScreenBeforeDay3 tests the cutscene id as < 0 where mm has <= CS_ID_NONE (the same
 * test; the form the game's code gives). MM3D keeps mm's file-level sCsIdList in PlayState (enTest4CsIdList). */
#include "game/actors/En_Test4/z_en_test4.h"

extern "C" {

void EnTest4_GetBellTimeOnDay3(EnTest4* self) {
    if ((CURRENT_TIME >= CLOCK_TIME(6, 0)) && (CURRENT_TIME <= CLOCK_TIME(18, 0))) {
        if (CURRENT_TIME < CLOCK_TIME(17, 30)) {
            self->nextBellTime = CLOCK_TIME(17, 30);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 36)) {
            self->nextBellTime = CLOCK_TIME(17, 36);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 42)) {
            self->nextBellTime = CLOCK_TIME(17, 42);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 48)) {
            self->nextBellTime = CLOCK_TIME(17, 48);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 54)) {
            self->nextBellTime = CLOCK_TIME(17, 54);
        } else {
            self->nextBellTime = CLOCK_TIME(0, 0);
        }
    } else if (CURRENT_TIME > CLOCK_TIME(6, 0)) {
        self->nextBellTime = CLOCK_TIME(0, 0);
    } else if (CURRENT_TIME < CLOCK_TIME(0, 10)) {
        self->nextBellTime = CLOCK_TIME(0, 10);
    } else if (CURRENT_TIME < CLOCK_TIME(0, 20)) {
        self->nextBellTime = CLOCK_TIME(0, 20);
    } else if (CURRENT_TIME < CLOCK_TIME(0, 30)) {
        self->nextBellTime = CLOCK_TIME(0, 30);
    } else if (CURRENT_TIME < CLOCK_TIME(0, 40)) {
        self->nextBellTime = CLOCK_TIME(0, 40);
    } else if (CURRENT_TIME < CLOCK_TIME(0, 50)) {
        self->nextBellTime = CLOCK_TIME(0, 50);
    } else if (CURRENT_TIME < CLOCK_TIME(1, 0)) {
        self->nextBellTime = CLOCK_TIME(1, 0);
    } else if (CURRENT_TIME < CLOCK_TIME(1, 10)) {
        self->nextBellTime = CLOCK_TIME(1, 10);
    } else if (CURRENT_TIME < CLOCK_TIME(1, 20)) {
        self->nextBellTime = CLOCK_TIME(1, 20);
    } else if (CURRENT_TIME < CLOCK_TIME(1, 30) - 1) {
        self->nextBellTime = CLOCK_TIME(1, 30) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(1, 40) - 1) {
        self->nextBellTime = CLOCK_TIME(1, 40) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(1, 50) - 1) {
        self->nextBellTime = CLOCK_TIME(1, 50) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(2, 0)) {
        self->nextBellTime = CLOCK_TIME(2, 0);
    } else if (CURRENT_TIME < CLOCK_TIME(2, 10)) {
        self->nextBellTime = CLOCK_TIME(2, 10);
    } else if (CURRENT_TIME < CLOCK_TIME(2, 20)) {
        self->nextBellTime = CLOCK_TIME(2, 20);
    } else if (CURRENT_TIME < CLOCK_TIME(2, 30)) {
        self->nextBellTime = CLOCK_TIME(2, 30);
    } else if (CURRENT_TIME < CLOCK_TIME(2, 40)) {
        self->nextBellTime = CLOCK_TIME(2, 40);
    } else if (CURRENT_TIME < CLOCK_TIME(2, 50)) {
        self->nextBellTime = CLOCK_TIME(2, 50);
    } else if (CURRENT_TIME < CLOCK_TIME(3, 0)) {
        self->nextBellTime = CLOCK_TIME(3, 0);
    } else if (CURRENT_TIME < CLOCK_TIME(3, 10)) {
        self->nextBellTime = CLOCK_TIME(3, 10);
    } else if (CURRENT_TIME < CLOCK_TIME(3, 20)) {
        self->nextBellTime = CLOCK_TIME(3, 20);
    } else if (CURRENT_TIME < CLOCK_TIME(3, 30)) {
        self->nextBellTime = CLOCK_TIME(3, 30);
    } else if (CURRENT_TIME < CLOCK_TIME(3, 40)) {
        self->nextBellTime = CLOCK_TIME(3, 40);
    } else if (CURRENT_TIME < CLOCK_TIME(3, 50)) {
        self->nextBellTime = CLOCK_TIME(3, 50);
    } else if (CURRENT_TIME < CLOCK_TIME(4, 0)) {
        self->nextBellTime = CLOCK_TIME(4, 0);
    } else if (CURRENT_TIME < CLOCK_TIME(4, 10)) {
        self->nextBellTime = CLOCK_TIME(4, 10);
    } else if (CURRENT_TIME < CLOCK_TIME(4, 20)) {
        self->nextBellTime = CLOCK_TIME(4, 20);
    } else if (CURRENT_TIME < CLOCK_TIME(4, 30) - 1) {
        self->nextBellTime = CLOCK_TIME(4, 30) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(4, 40) - 1) {
        self->nextBellTime = CLOCK_TIME(4, 40) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(4, 50) - 1) {
        self->nextBellTime = CLOCK_TIME(4, 50) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(5, 0)) {
        self->nextBellTime = CLOCK_TIME(5, 0);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 5)) {
        self->nextBellTime = CLOCK_TIME(5, 5);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 10)) {
        self->nextBellTime = CLOCK_TIME(5, 10);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 15) - 1) {
        self->nextBellTime = CLOCK_TIME(5, 15) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(5, 20)) {
        self->nextBellTime = CLOCK_TIME(5, 20);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 25) - 1) {
        self->nextBellTime = CLOCK_TIME(5, 25) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(5, 30)) {
        self->nextBellTime = CLOCK_TIME(5, 30);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 33) - 1) {
        self->nextBellTime = CLOCK_TIME(5, 33) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(5, 36)) {
        self->nextBellTime = CLOCK_TIME(5, 36);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 39) - 1) {
        self->nextBellTime = CLOCK_TIME(5, 39) - 1;
    } else if (CURRENT_TIME < CLOCK_TIME(5, 42)) {
        self->nextBellTime = CLOCK_TIME(5, 42);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 45)) {
        self->nextBellTime = CLOCK_TIME(5, 45);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 48)) {
        self->nextBellTime = CLOCK_TIME(5, 48);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 51)) {
        self->nextBellTime = CLOCK_TIME(5, 51);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 54)) {
        self->nextBellTime = CLOCK_TIME(5, 54);
    } else if (CURRENT_TIME < CLOCK_TIME(5, 57)) {
        self->nextBellTime = CLOCK_TIME(5, 57);
    } else if (CURRENT_TIME < CLOCK_TIME(6, 0)) {
        self->nextBellTime = CLOCK_TIME(6, 0);
    }
}

void EnTest4_GetBellTimeAndShrinkScreenBeforeDay3(EnTest4* self, PlayState* play) {
    gCommonData.screenScale = 1000.0f;

    if ((CURRENT_TIME >= CLOCK_TIME(6, 0)) && (CURRENT_TIME < CLOCK_TIME(18, 0))) {
        if (CURRENT_TIME < CLOCK_TIME(17, 30)) {
            self->nextBellTime = CLOCK_TIME(17, 30);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 36)) {
            self->nextBellTime = CLOCK_TIME(17, 36);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 42)) {
            self->nextBellTime = CLOCK_TIME(17, 42);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 48)) {
            self->nextBellTime = CLOCK_TIME(17, 48);
        } else if (CURRENT_TIME < CLOCK_TIME(17, 54)) {
            self->nextBellTime = CLOCK_TIME(17, 54);
        } else {
            self->nextBellTime = CLOCK_TIME(5, 30);
        }
    } else {
        if (CURRENT_TIME < CLOCK_TIME(5, 30)) {
            self->nextBellTime = CLOCK_TIME(5, 30);
        } else if (CURRENT_TIME < CLOCK_TIME(5, 36)) {
            self->nextBellTime = CLOCK_TIME(5, 36);
        } else if (CURRENT_TIME < CLOCK_TIME(5, 42)) {
            self->nextBellTime = CLOCK_TIME(5, 42);
            gCommonData.screenScale -= 50.0f;
        } else if (CURRENT_TIME < CLOCK_TIME(5, 48)) {
            self->nextBellTime = CLOCK_TIME(5, 48);
            gCommonData.screenScale -= 100.0f;
        } else if (CURRENT_TIME < CLOCK_TIME(5, 54)) {
            self->nextBellTime = CLOCK_TIME(5, 54);
            gCommonData.screenScale -= 150.0f;
        } else if (CURRENT_TIME < CLOCK_TIME(6, 0)) {
            self->nextBellTime = CLOCK_TIME(17, 30);
            gCommonData.screenScale -= 200.0f;
        } else {
            self->nextBellTime = CLOCK_TIME(17, 30);
        }

        if ((play->enTest4CsIdList[self->daytimeIndex] < 0) || (play->actorCtx.flags & ACTORCTX_FLAG_TELESCOPE_ON) ||
            (CURRENT_DAY == 3) || (CURRENT_TIME >= CLOCK_TIME(17, 0))) {
            gCommonData.screenScale = 1000.0f;
        }
        if (gCommonData.screenScale != 1000.0f) {
            gCommonData.screenScaleFlag = true;
        }
    }
}
}
