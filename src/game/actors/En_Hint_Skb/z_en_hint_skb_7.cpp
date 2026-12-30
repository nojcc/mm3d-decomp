/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * func_80C21468 and EnHintSkb_PostLimbDraw, together because the second's static follows the first's in the game's data
 * (0x678D60 to 0x678D6C). `this` is `self`, and mm's static vectors are built on first use, so they are Vec3fCtor
 * (0x4E9EB8, 0x2BC4F4). Matrix_MultZero uses CopyF32.
 * MM3D's EnHintSkb_PostLimbDraw gets the limb's matrix, which Collider_UpdateSpheres takes too (0x2BC554), and sets the
 * focus point first, from limb 16 (0x2BC51C to 0x2BC538), where mm sets it from the ribcage in
 * EnHintSkb_OverrideLimbDraw. The body parts are made by FUN_004a27b4, which also takes the limb, the matrix, 0 and
 * unk_FE0, and FUN_00224540 is Matrix_MultVec3f on the limb's matrix. MM3D's limbs have other numbers: 18 is where mm
 * has the head and 20 where it has the jaw, and the damage effect's are 1, 7, 8, 9, 3, 4, 5, 26, 27, 28, 22, 23 and 24,
 * compared in that order (0x2BC614 to 0x2BC65C). */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

void func_80C21468(EnHintSkb* self, PlayState* play) {
    static Color_RGBA8 D_80C21E44 = { 170, 255, 255, 255 };
    static Color_RGBA8 D_80C21E48 = { 200, 200, 255, 255 };
    static Vec3fCtor D_80C21E4C(0.0f, -1.0f, 0.0f);
    Vec3f sp84;
    s32 bodyPartsCount;
    s16 temp_s1;
    s32 i;

    if (self->unk_FDC & 2) {
        bodyPartsCount = ENHINTSKB_BODYPART_MAX - 1;
    } else {
        bodyPartsCount = ENHINTSKB_BODYPART_MAX;
    }

    SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 30, NA_SE_EV_ICE_BROKEN);

    for (i = 0; i < bodyPartsCount; i++) {
        temp_s1 = Math_Vec3f_Yaw(&self->actor.world.pos, &self->bodyPartsPos[i]);

        sp84.x = Math_SinS(temp_s1) * 3.0f;
        sp84.z = Math_CosS(temp_s1) * 3.0f;
        sp84.y = (Rand_ZeroOne() * 4.0f) + 4.0f;

        EffectSsEnIce_Spawn(play, &self->bodyPartsPos[i], 0.6f, &sp84, &D_80C21E4C, &D_80C21E44, &D_80C21E48, 30);
    }
}

void EnHintSkb_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_80C21E70(800.0f, 1200.0f, 0.0f);
    EnHintSkb* self = (EnHintSkb*)thisx;

    if (limbIndex == 16) {
        Matrix_MultZero(mtx, &self->actor.focus.pos);
    }

    if (!(self->unk_FDC & 8)) {
        Collider_UpdateSpheres(limbIndex, &self->collider, mtx);

        if ((limbIndex == 18) && (self->unk_FDC & 1) && !(self->unk_FDC & 2)) {
            FUN_004a27b4(&self->actor, play, 1, limbIndex, mtx, 0, &self->unk_FE0);
            self->unk_FDC |= 2;
        } else if ((self->unk_FDC & 4) && !(self->unk_FDC & 8) && ((limbIndex != 18) || !(self->unk_FDC & 1)) &&
                   (limbIndex != 20)) {
            FUN_004a27b4(&self->actor, play, 1, limbIndex, mtx, 0, &self->unk_FE0);
        }

        if (self->drawDmgEffTimer != 0) {
            if ((limbIndex == 1) || (limbIndex == 7) || (limbIndex == 8) || (limbIndex == 9) || (limbIndex == 3) ||
                (limbIndex == 4) || (limbIndex == 5) || (limbIndex == 26) || (limbIndex == 27) || (limbIndex == 28) ||
                (limbIndex == 22) || (limbIndex == 23) || (limbIndex == 24)) {
                Matrix_MultZero(mtx, &self->bodyPartsPos[self->bodyPartsCount]);
                self->bodyPartsCount++;
            } else if ((limbIndex == 18) && !(self->unk_FDC & 2)) {
                FUN_00224540(&self->bodyPartsPos[self->bodyPartsCount], mtx, &D_80C21E70);
                self->bodyPartsCount++;
            }
        }
    }
}
}
