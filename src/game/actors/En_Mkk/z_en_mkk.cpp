/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mkk/z_en_mkk.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A4E100 sets
 * primColorSelect to 4 (mm's 3), func_80A4E190's timer is scaled to 30 frames a second, the mm value
 * (Rand_ZeroOne() * 20.0f + 10) times 3.0f / 2.0f, rounded, func_80A4E2B8 sets unk_14E to 45 (mm's 30, scaled
 * likewise), and func_80A4EDF0 sets gravity before draw and update (mm sets it after them).
 * MM3D inlines func_80A4E190 into func_80A4E100 and also has it out of line (func_80A4E2E8 calls it).
 * func_80A4E0CC is static (inlined in func_80A4EE48, which is otherwise mm's), as is func_80A4E2B8 (inlined in
 * func_80A4E1F0; MM3D's out-of-line copy at 0x303B50, which z_en_mkk_2.cpp's func_80A4E60C calls, is not a
 * function entry of config/us/functions.csv).
 * FUN_00324dc4 is mm's EnMkk_Destroy, by the destroy slot of the actor's profile (named FUN_: other functions share
 * its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x324DE8). func_80A4F16C, the update func_80A4EDF0
 * sets, is mm's.
 * func_80A4F4C8 is the draw that 0x54E3E8 sets (0x54E4F8) beside func_80A4F16C as the update, as mm's func_80A4EEF4
 * does. mm's draws display lists with alpha as the env colour's alpha. MM3D's draws nothing while alpha is 0
 * (0x45BF28); otherwise it sets the model material's unk_4F2 (0x45BF4C), makes material colour 0 white with
 * D_00624DE8[primColorSelect] / 255 as its alpha (0x45BF78) and colour 4 white with alpha / 255 (0x45BFAC), and draws
 * the skeleton (0x45BFD0) with the limb callbacks FUN_002f0560, which returns 0, and FUN_002bcd28. */
#include "game/actors/En_Mkk/z_en_mkk.h"

extern "C" {

void func_80A4E190(EnMkk* self) {
    self->unk_14E = ((s32)(Rand_ZeroOne() * 20.0f) + 10) * 3.0f / 2.0f + 0.5f;
    if (self->unk_149 != 0) {
        self->unk_149--;
    }
    self->actionFunc = func_80A4E1F0;
}

void func_80A4E100(EnMkk* self, PlayState* play) {
    s32 newAlpha;

    if (self->unk_14B & 4) {
        newAlpha = self->alpha + 15;
    } else {
        newAlpha = self->alpha + 5;
    }
    if (newAlpha >= 255) {
        self->primColorSelect = 4;
        self->collider.base.acFlags |= AC_ON;
        self->alpha = 255;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        self->unk_14B &= ~4;
        func_80A4E190(self);
    } else {
        self->alpha = newAlpha;
    }
}

static void func_80A4E0CC(EnMkk* self) {
    self->alpha = 0;
    self->unk_14B |= 3;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = func_80A4E100;
}

void func_80A4EE48(EnMkk* self, PlayState* play) {
    if (self->unk_14E > 0) {
        self->unk_14E--;
        if (self->unk_14E == 0) {
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        }
    } else if ((self->actor.xzDistToPlayer < self->unk_178) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
        self->actor.update = EnMkk_Update;
        self->actor.draw = EnMkk_Draw;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        func_80A4E0CC(self);
    }
}

static void func_80A4E2B8Inline(EnMkk* self) {
    self->unk_14E = 45;
    self->unk_150 = self->actor.shape.rot.y;
    self->unk_14B &= ~1;
    self->actionFunc = func_80A4E2E8;
}

void func_80A4E1F0(EnMkk* self, PlayState* play) {
    self->unk_14E--;
    if (self->unk_14E == 0) {
        func_80A4E2B8Inline(self);
    }
}

void func_80A4EDF0(EnMkk* self) {
    self->alpha = 0;
    self->unk_14B |= 3;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.gravity = -0.5f;
    self->actor.draw = NULL;
    self->actor.update = func_80A4F16C;
    self->unk_14E = self->unk_152;
    self->actionFunc = func_80A4EE48;
}

void FUN_00324dc4(Actor* thisx, PlayState* play) {
    EnMkk* self = (EnMkk*)thisx;

    Collider_DestroySphere(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}

void func_80A4F16C(Actor* thisx, PlayState* play) {
    EnMkk* self = (EnMkk*)thisx;

    self->actionFunc(self, play);
}

void func_80A4F4C8(Actor* thisx, PlayState* play) {
    EnMkk* self = (EnMkk*)thisx;

    if (self->alpha != 0) {
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, true);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 0, 1.0f, 1.0f, 1.0f,
                     D_00624DE8[self->primColorSelect] / 255.0f);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 0);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, self->alpha / 255.0f);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0560, FUN_002bcd28, &self->actor, 1);
    }
}
}
