/* armcc 5.04 b82 matched TU. */
/* FUN_00304698 (0x304698): gives it a random speed and starts FUN_00561ec8. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Prz/z_en_prz.h"

extern "C" {

void FUN_00304698(EnPrz* self) {
    self->actor.speed = Rand_CenteredFloat(1.0f) + 4.0f;
    EnPrz_ChangeAnim(self, 0);
    self->unk_1EA = 1;
    self->actionFunc = FUN_00561ec8;
}

// 0x327E7C, mm's EnPrz_Destroy by the destroy slot of the actor's profile (0x6818AC); mm's is empty, MM3D's frees the
// skeleton.
void FUN_00327e7c(Actor* thisx, PlayState* play) {
    EnPrz* self = (EnPrz*)thisx;

    FUN_001fd148(&self->skelAnime);
}

extern DamageTable DAT_0068181a;          // 0x0068181A
extern ColliderCylinderInit DAT_00681850; // 0x00681850

#ifdef NON_MATCHING
// From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
// src/overlays/actors/ovl_En_Prz/z_en_prz.c. `this` is `self`. MM3D's: the skeleton is made by FUN_00222064 and played
// at 1.5, a flag is set in unk_020, skelAnime.unk_89 is set, unk_1E4 is set before unk_20C (0x327D28) and yOffset
// before unk_1E6 (0x327DB4). About 20 words off, 2 instructions short: from 0x327D48, the order in which the skeleton's
// arguments are stored.
void EnPrz_Init(Actor* thisx, PlayState* play) {
    EnPrz* self = (EnPrz*)thisx;

    self->unk_1E4 = self->actor.world.rot.y;
    self->unk_20C = 0.01f;

    Actor_SetScale(&self->actor, 0.01f);

    self->actor.attentionRangeType = ATTENTION_RANGE_3;
    self->unk_1E8 = 255;
    self->actor.hintId = TATL_HINT_ID_SKULLFISH;
    self->actor.colChkInfo.damageTable = &DAT_0068181a;
    self->actor.colChkInfo.health = 1;

    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 3, self->jointTable, self->morphTable, 4);
    self->skelAnime.unk_3C.playSpeed = 1.5f;
    self->skelAnime.unk_89 = 1;
    self->actor.unk_020[0] |= 8;

    self->actor.shape.yOffset = 500.0f;
    self->unk_1E6 = ENPRZ_GET(&self->actor);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;

    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &DAT_00681850);
    Math_Vec3f_Copy(&self->unk_1D8, &self->actor.world.pos);

    self->unk_220 = &self->actor;
    self->unk_1EC = 255;
    self->unk_202 = Rand_CenteredFloat((self->unk_1E6 * 100.0f) + 1000.0f);

    FUN_00304698(self);
}
#endif
}
