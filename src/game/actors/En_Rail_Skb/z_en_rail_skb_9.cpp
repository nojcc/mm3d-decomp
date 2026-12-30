/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * EnRailSkb_PostLimbDraw. `this` is `self`. MM3D's: it gets the limb's matrix, which Collider_UpdateSpheres takes too
 * (0x2BD194); D_80B734D0 is built on the stack (0x2BD170 to 0x2BD178), where mm's is static; the ribcage's focus point,
 * which mm sets in EnRailSkb_OverrideLimbDraw, is set here, as the first arm of the chain that makes the parts, so the
 * ribcage makes none (0x2BD198 to 0x2BD1DC); the parts are made by FUN_004a27b4, which also takes the limb, the matrix,
 * 0 and unk_FFC (0x2BD21C to 0x2BD238, 0x2BD2DC to 0x2BD2F8); FUN_00224540 is Matrix_MultVec3f on the limb's matrix;
 * and Matrix_MultZero, with CopyF32, copies the body part's position through core registers (0x2BD338 to 0x2BD358).
 * MM3D's limbs have other numbers: 17 is the ribcage, 18 the head and 20 the jaw, and the damage effect's are 1, 3, 4,
 * 5, 7, 8, 9, 26, 27, 28, 22, 23 and 24. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

void EnRailSkb_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    Vec3fCtor D_80B734D0(800.0f, 1200.0f, 0.0f);
    EnRailSkb* self = (EnRailSkb*)thisx;

    if (!(self->unk_402 & 0x80)) {
        Collider_UpdateSpheres(limbIndex, &self->collider, mtx);

        if (limbIndex == 17) {
            Vec3fCtor sp24(0.0f, 1000.0f, 0.0f);

            FUN_00224540(&self->actor.focus.pos, mtx, &sp24);
        } else if ((limbIndex == 18) && (self->unk_402 & 1) && !(self->unk_402 & 2)) {
            FUN_004a27b4(&self->actor, play, 1, limbIndex, mtx, 0, &self->unk_FFC);
            self->unk_402 |= 2;
        } else if ((self->unk_402 & 0x40) && ((limbIndex != 18) || !(self->unk_402 & 1)) && (limbIndex != 20)) {
            FUN_004a27b4(&self->actor, play, 1, limbIndex, mtx, 0, &self->unk_FFC);
        }

        if (self->drawDmgEffTimer != 0) {
            if ((limbIndex == 1) || (limbIndex == 3) || (limbIndex == 4) || (limbIndex == 5) || (limbIndex == 7) ||
                (limbIndex == 8) || (limbIndex == 9) || (limbIndex == 26) || (limbIndex == 27) || (limbIndex == 28) ||
                (limbIndex == 22) || (limbIndex == 23) || (limbIndex == 24)) {
                Matrix_MultZero(mtx, &self->bodyPartsPos[self->bodyPartsCount]);
                self->bodyPartsCount++;
            } else if ((limbIndex == 18) && !(self->unk_402 & 2)) {
                FUN_00224540(&self->bodyPartsPos[self->bodyPartsCount], mtx, &D_80B734D0);
                self->bodyPartsCount++;
            }
        }
    }
}
}
