/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jg/z_en_jg.c.
 * EnJg_PostLimbDraw. mm's `this` is `self`, set first as in mm, whose four vectors are outside the function; MM3D
 * builds them on first use, so they are Vec3fCtor in it (0x2BC7A8 to 0x2BC898). MM3D's: the limb's matrix is an
 * argument, and FUN_00224540 is Matrix_MultVec3f on it. The head is limb 12 and the lower lip 16 (0x2BC89C, 0x2BC8A4).
 * The focus offset is (2840, -120, -80), mm's (0, 0, 0) (0x2BC95C), the focus point is then lowered by 30, and
 * lockOnArrowOffset is 30 over the actor's scale (0x2BC92C to 0x2BC944). The breath uses a copy of the limb's matrix
 * (0x2BC8B4), which Mtx_RotateYS turns (FUN_00226120, 0x2BC8E4) where mm calls Matrix_RotateYS. */
#include "game/actors/En_Jg/z_en_jg.h"

extern "C" {

void EnJg_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnJg* self = (EnJg*)thisx;
    static Vec3fCtor sFocusOffset(2840.0f, -120.0f, -80.0f);
    static Vec3fCtor sBreathPosOffset(1000.0f, -500.0f, 0.0f);
    static Vec3fCtor sBreathVelOffset(0.0f, 0.0f, 0.75f);
    static Vec3fCtor sBreathAccelOffset(0.0f, 0.0f, -0.07f);

    if (limbIndex == 12) {
        FUN_00224540(&self->actor.focus.pos, mtx, &sFocusOffset);
        self->actor.focus.pos.y -= 30.0f;
        self->actor.lockOnArrowOffset = 30.0f / self->actor.scale.y;
    }

    if (limbIndex == 16) {
        Mtx34 breathMtx(*mtx);

        FUN_00224540(&self->breathPos, &breathMtx, &sBreathPosOffset);
        Mtx_RotateYS(&breathMtx, self->actor.shape.rot.y, MTXMODE_NEW);
        FUN_00224540(&self->breathVelocity, &breathMtx, &sBreathVelOffset);
        FUN_00224540(&self->breathAccel, &breathMtx, &sBreathAccelOffset);
    }
}
}
