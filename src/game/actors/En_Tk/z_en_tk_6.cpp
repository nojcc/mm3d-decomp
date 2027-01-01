/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tk/z_en_tk.c.
 * FUN_0048c7a4 (0x48C7A4) is mm's EnTk_PostLimbDraw. `this` is `self`. MM3D's: the limb's matrix is an argument; the
 * limbs are 17 and 1 (0x48C7FC, 0x48C804); no display list is drawn; D_80AEFA84 is a static built on first use.
 * D_80AEF8E8 and func_80AED38C are the file's context: the game keeps mm's array at 0x685FD0, just before the guard of
 * the static vector at 0x685FD4 (0x48C83C), so it has one element where mm's has two. MM3D's func_80AED38C, inlined at
 * 0x370D0C, reads it with the index itself, not mm's index + 1 (0x370D14, 0x370D34), keeps the elapsed time as a float
 * (0x370D6C) and always starts from the output's time0.
 * Matrix_MultZero copies each float with CopyF32, matching the ldr and str pairs at 0x48C80C to 0x48C820 (CONTRIBUTING
 * section 6). */
#include "game/actors/En_Tk/z_en_tk.h"
#include "z3Dsubs.h"

extern "C" {

static s32 D_80AEF8E8[1] = { 0 };

#ifdef NON_MATCHING
// Context only: the game's copy is inlined in the function at 0x370B24.
s32 func_80AED38C(EnTk* self, PlayState* play, ScheduleOutput* scheduleOutput) {
    u16 sp1E = SCRIPT_TIME_NOW;
    u8 pathIndex = ENTK_GET_PATH_INDEX(&self->actor);
    u16 phi_a1;
    s32 index = scheduleOutput->result - 1;
    u16 tmp;

    self->timePath = SubS_GetAdditionalPath(play, pathIndex, D_80AEF8E8[index]);
    if (self->timePath == NULL) {
        return false;
    }

    phi_a1 = scheduleOutput->time0;
    self->timePathTotalTime = scheduleOutput->time1 - phi_a1;
    self->timePathElapsedTime = sp1E - phi_a1;
    tmp = phi_a1 = self->timePath->count - (SUBS_TIME_PATHING_ORDER - 1);
    self->timePathWaypointTime = self->timePathTotalTime / tmp;
    self->timePathWaypoint =
        (s32)(self->timePathElapsedTime / self->timePathWaypointTime) + (SUBS_TIME_PATHING_ORDER - 1);
    self->unk_3CE &= ~4;
    self->unk_3CE &= ~8;
    return true;
}
#endif

void FUN_0048c7a4(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_80AEFA84(0.0f, 0.0f, 4600.0f);
    EnTk* self = (EnTk*)thisx;

    if (self->unk_2B0 != 2) {
        switch (limbIndex) {
            case 17:
                Matrix_MultZero(mtx, &self->actor.focus.pos);
                break;

            case 1:
                FUN_00224540(&self->unk_2B4, mtx, &D_80AEFA84);
                break;

            default:
                break;
        }
    }
}
}
