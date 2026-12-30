/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Takaraya/z_en_takaraya.c.
 * EnTakaraya_Destroy is kept out of the other units so the statics there stay inlined. `this` is `self`.
 * After the week-event clear it frees the skeleton and tails into FUN_001fdb54.
 * FUN_003c2d50 (0x3C2D50) and FUN_003c2e1c (0x3C2E1C) are mm's EnTakaraya_OverrideLimbDraw and
 * EnTakaraya_TransformLimbDraw. MM3D's: they turn the limb's matrix, where mm adds to rot->x and turns the current
 * matrix, and the head is limb 4 (0x3C2D54, 0x3C2E20). mm writes focus.pos through thisx and headRot through this;
 * here both go through self (0x3C2EEC). */
#include "game/actors/En_Takaraya/z_en_takaraya.h"

extern "C" {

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

s32 FUN_003c2d50(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnTakaraya* self = (EnTakaraya*)thisx;

    if (limbIndex == 4) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}

void FUN_003c2e1c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnTakaraya* self = (EnTakaraya*)thisx;

    if (limbIndex == 4) {
        Mtx_RotateYSInline(mtx, 0x400 - self->headRot.x, MTXMODE_APPLY);
        Mtx_MultVecX(mtx, 500.0f, &self->actor.focus.pos);
    }
}
}
