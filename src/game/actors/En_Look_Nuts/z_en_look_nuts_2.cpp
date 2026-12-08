/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Look_Nuts/z_en_look_nuts.c:
 * EnLookNuts_StandAndWait, which calls EnLookNuts_SetupPatrol (z_en_look_nuts.cpp) out of line where armcc would
 * inline it in one unit. `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: FUN_004cfab0 is SkelAnime_Update,
 * mm's file-level D_80A6862C is PlayState's unk_CDC0, and the timers are scaled for 30 fps: eventTimer is set to 15, 8
 * and 30 (mm's 10, 5 and 20). Cases 6 and 8 set headRotTarget before waitTimer and eventTimer (mm sets it between or
 * after them).
 */
#include "game/actors/En_Look_Nuts/z_en_look_nuts.h"

extern "C" {

void EnLookNuts_StandAndWait(EnLookNuts* self, PlayState* play) {
    s16 randOffset;

    FUN_004cfab0(&self->skelAnime);
    Math_ApproachZeroF(&self->actor.speed, 0.3f, 1.0f);
    if (!Play_InCsMode(play) && !play->unk_CDC0 && (self->eventTimer == 0)) {
        self->eventTimer = 15;
        switch (self->waitTimer) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                self->waitTimer++;
                self->headRotTarget.y *= -1.0f;
                break;

            case 5:
                self->headRotTarget.y = 0.0f;
                randOffset = Rand_S16Offset(1, 2);
                self->eventTimer = 0;
                self->waitTimer += randOffset;
                break;

            case 6:
                if (fabsf(self->headRotTarget.y - self->headRot.y) < 10.0f) {
                    self->headRotTarget.x = 4000.0f;
                    self->waitTimer = 10;
                    self->eventTimer = 8;
                }
                break;

            case 7:
                if (fabsf(self->headRotTarget.y - self->headRot.y) < 10.0f) {
                    self->headRotTarget.z = 4000.0f;
                    self->waitTimer++;
                }
                break;

            case 8:
                self->headRotTarget.z = -8000.0f;
                self->waitTimer = 10;
                self->eventTimer = 30;
                break;

            case 10:
                Math_Vec3f_Copy(&self->headRotTarget, &gZeroVec3f);
                self->waitTimer = 11;
                break;

            case 11:
                if ((fabsf(self->headRot.x) < 30.0f) && (fabsf(self->headRot.y) < 30.0f) &&
                    (fabsf(self->headRot.z) < 30.0f)) {
                    self->waitTimer = 12;
                }
                break;

            default:
                break;
        }
        if (self->waitTimer == 12) {
            self->waitTimer = 0;
            EnLookNuts_SetupPatrol(self);
        }
    }
}
}
