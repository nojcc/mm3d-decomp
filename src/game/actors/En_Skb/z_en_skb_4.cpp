/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Skb/z_en_skb.c.
 * func_80996BEC and EnSkb_PostLimbDraw, together because the second's static follows the first's in the game's data
 * (0x683318 to 0x683324). `this` is `self`, and mm's static vectors are built on first use, so they are Vec3fCtor
 * (0x4A4F98, 0x2AF9DC). Matrix_MultZero uses CopyF32.
 * MM3D's EnSkb_PostLimbDraw gets the limb's matrix, which Collider_UpdateSpheres takes too (0x2AFA10), and sets the
 * focus point from limb 17, where mm sets it from the ribcage in EnSkb_OverrideLimbDraw, as the first arm of the chain
 * that makes the parts, so limb 17 makes none (0x2AFA14 to 0x2AFA6C). The parts are made by FUN_004a27b4, which also
 * takes the limb, the matrix, 0 and unk_FE0, and FUN_00224540 is Matrix_MultVec3f on the limb's matrix. MM3D's limbs
 * have other numbers: 18 is where mm has the head and 20 where it has the jaw, and the damage effect's are 1, 3, 4, 5,
 * 7, 8, 9, 26, 27, 28, 22, 23 and 24. */
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

void func_80996BEC(EnSkb* self, PlayState* play) {
    static Color_RGBA8 D_80997550 = { 170, 255, 255, 255 };
    static Color_RGBA8 D_80997554 = { 200, 200, 255, 255 };
    static Vec3fCtor D_80997558(0.0f, -1.0f, 0.0f);
    Vec3f sp84;
    s32 i;
    s16 yaw;
    s32 bodyPartsCount;

    if (self->unk_FD0 & 2) {
        bodyPartsCount = ENSKB_BODYPART_MAX - 1;
    } else {
        bodyPartsCount = ENSKB_BODYPART_MAX;
    }

    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EV_ICE_BROKEN);

    for (i = 0; i < bodyPartsCount; i++) {
        yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &self->bodyPartsPos[i]);
        sp84.x = Math_SinS(yaw) * 3.0f;
        sp84.z = Math_CosS(yaw) * 3.0f;
        sp84.y = (Rand_ZeroOne() * 4.0f) + 4.0f;
        EffectSsEnIce_Spawn(play, &self->bodyPartsPos[i], 0.6f, &sp84, &D_80997558, &D_80997550, &D_80997554, 30);
    }
}

void EnSkb_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_80997564(800.0f, 1200.0f, 0.0f);
    EnSkb* self = (EnSkb*)thisx;

    Collider_UpdateSpheres(limbIndex, &self->collider, mtx);

    if (limbIndex == 17) {
        Matrix_MultZero(mtx, &self->actor.focus.pos);
    } else if ((self->unk_FD0 & 1) && !(self->unk_FD0 & 2)) {
        if (limbIndex == 18) {
            FUN_004a27b4(&self->actor, play, 1, limbIndex, mtx, 0, &self->unk_FE0);
            self->unk_FD0 |= 2;
        }
    } else if ((self->unk_FD0 & 0x40) && !(self->unk_FD0 & 0x80) && ((limbIndex != 18) || !(self->unk_FD0 & 1)) &&
               (limbIndex != 20)) {
        FUN_004a27b4(&self->actor, play, 1, limbIndex, mtx, 0, &self->unk_FE0);
    }

    if (self->drawDmgEffTimer != 0) {
        if ((limbIndex == 1) || (limbIndex == 3) || (limbIndex == 4) || (limbIndex == 5) || (limbIndex == 7) ||
            (limbIndex == 8) || (limbIndex == 9) || (limbIndex == 26) || (limbIndex == 27) || (limbIndex == 28) ||
            (limbIndex == 22) || (limbIndex == 23) || (limbIndex == 24)) {
            Matrix_MultZero(mtx, &self->bodyPartsPos[self->bodyPartsCount]);
            self->bodyPartsCount++;
        } else if ((limbIndex == 18) && !(self->unk_FD0 & 2)) {
            FUN_00224540(&self->bodyPartsPos[self->bodyPartsCount], mtx, &D_80997564);
            self->bodyPartsCount++;
        }
    }
}
}
