/* armcc 5.04 b82. NON_MATCHING: see EnOsn_Draw. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Osn/z_en_osn.c.
 * EnOsn_Draw. `this` is `self`. MM3D's:
 * - it draws with a copy of the actor's matrix (0x3A1F5C)
 * - it shows and hides joints of the model before it draws. 0 is hidden in the two organ animations, where mm's
 *   EnOsn_OverrideLimbDraw leaves out the backpack (0x3A1FA4), and in OSN_ANIM_ORGAN_PLAY 5 is hidden and 8 shown
 *   (0x3A1FB4 to 0x3A1FC8). 6 and 7 are shown in the three animations where mm's EnOsn_PostLimbDraw draws Majora's
 *   Mask (0x3A1FCC to 0x3A200C)
 * - the eyes and the mouth are frames of two face animations, updated in each branch, where mm sets two texture
 *   segments (0x3A2024 to 0x3A204C, 0x3A2118 to 0x3A2140, 0x3A21A4 to 0x3A2204)
 * - the text id comes from Message_GetCurrentTextId, inlined (0x3A20E8 to 0x3A20F4)
 * - the environment color is the material's constant color 4 (0x3A2078, 0x3A215C). The material's unk_4F2 is set when
 * he is opaque (0x3A216C) and cleared when he fades (0x3A2094), and its old value goes to unk_4F3; whether that stands
 * for mm's Scene_SetRenderModeXlu isn't known. When he fades, FUN_001b654c and FUN_001b6518 also set it up (0x3A2090,
 * 0x3A20AC)
 * - the limb callbacks are FUN_002f0688 and FUN_002bcf2c (0x3A20B0). */
#include "game/actors/En_Osn/z_en_osn.h"

extern "C" {

#ifdef NON_MATCHING

// 8 words off. The game stores the 0 it already holds for the draw's last argument (0x3A20A0); armcc sets it again.
void EnOsn_Draw(Actor* thisx, PlayState* play) {
    EnOsn* self = (EnOsn*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    FUN_0021aa04(self->skelAnime.model, 0);
    FUN_0021aa04(self->skelAnime.model, 5);
    FUN_0021aa14(self->skelAnime.model, 8);
    if ((self->animIndex == OSN_ANIM_ORGAN_PLAY) || (self->animIndex == OSN_ANIM_ORGAN_TALK)) {
        FUN_0021aa14(self->skelAnime.model, 0);
        if (self->animIndex == OSN_ANIM_ORGAN_PLAY) {
            FUN_0021aa14(self->skelAnime.model, 5);
            FUN_0021aa04(self->skelAnime.model, 8);
        }
    }
    FUN_0021aa14(self->skelAnime.model, 6);
    FUN_0021aa14(self->skelAnime.model, 7);
    if ((self->animIndex == OSN_ANIM_MASK_LOOK_AT) || (self->animIndex == OSN_ANIM_MASK_LOOK_FROM_START) ||
        (self->animIndex == OSN_ANIM_MASK_LOOK_FROM_LOOP)) {
        FUN_0021aa04(self->skelAnime.model, 6);
        FUN_0021aa04(self->skelAnime.model, 7);
    }

    if (self->alpha == 255) {
        if ((self->animIndex == OSN_ANIM_CHOKE) || (self->animIndex == OSN_ANIM_DESPAIR) ||
            (self->animIndex == OSN_ANIM_HAND_OUT_2) || (Message_GetCurrentTextId() == 0x1FCA)) {
            self->faceAnims.FUN_0021b124(0, 1);
            self->faceAnims.FUN_0021b124(1, 0);
            self->faceAnims.FUN_0021b098(play);
        } else if ((self->animIndex == OSN_ANIM_SHAKE_HEAD) || (self->animIndex == OSN_ANIM_REMINISCE) ||
                   (self->animIndex == OSN_ANIM_FAST_BOWS)) {
            self->faceAnims.FUN_0021b124(0, 2);
            self->faceAnims.FUN_0021b124(1, 1);
            self->faceAnims.FUN_0021b098(play);
        } else {
            self->faceAnims.FUN_0021b124(0, 0);
            self->faceAnims.FUN_0021b124(1, 0);
            self->faceAnims.FUN_0021b098(play);
        }
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, 1.0f);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, true);
        SkelAnime_DrawOpa(&self->skelAnime, &mtx, (void*)FUN_002f0688, FUN_002bcf2c, &self->actor, 0);
    } else {
        self->faceAnims.FUN_0021b124(0, 0);
        self->faceAnims.FUN_0021b124(1, 0);
        self->faceAnims.FUN_0021b098(play);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, self->alpha / 255.0f);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_001b654c((ModelMaterial*)self->actor.unk_17C, 1);
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, false);
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 1);
        SkelAnime_DrawOpa(&self->skelAnime, &mtx, (void*)FUN_002f0688, FUN_002bcf2c, &self->actor, 0);
    }
}

#endif

#ifdef NON_MATCHING
// mm's EnOsn_OverrideLimbDraw. 7 words off: the game reaches both fields from one address, 0x400
// into the actor (0x2F0694).
s32 FUN_002f0688(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    EnOsn* self = (EnOsn*)thisx;

    if (self->shouldRotateHead && (limbIndex == 11)) {
        Mtx_RotateXS(mtx, self->headRot.y, MTXMODE_APPLY);
    }
    return false;
}
#endif
}
