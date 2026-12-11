/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Drs/z_en_drs.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the EnDrs it is rather than cast from Actor. EnDrs_Setup (NON_MATCHING) tests moonMaskObjectSlot >= 0
 * (mm's > OBJECT_SLOT_NONE), builds the skeleton from the actor's object's archive (MM3D's FUN_004c3b88, 3 limbs to
 * mm's 4) and makes the Moon's Mask model (FUN_00203a30) before Actor_SetScale. */
#include "game/actors/En_Drs/z_en_drs.h"

extern "C" {

void EnDrs_Init(EnDrs* self, PlayState* play) {
    self->moonMaskObjectSlot = SubS_GetObjectSlot(OBJECT_MSMO, play);
    self->actionFunc = EnDrs_Setup;
}

#ifdef NON_MATCHING
// 6 words off: the game indexes the object slots in r0 with the stride in r2 (armcc: r1) and sets the animation
// argument's -1 after jointTable's address.
void EnDrs_Setup(EnDrs* self, PlayState* play) {
    ZARInfo* zarInfo;

    if ((self->moonMaskObjectSlot >= 0) && SubS_IsObjectLoaded(self->moonMaskObjectSlot, play)) {
        ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
        zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
        FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                     (struct AnimationHeader*)-1, self->jointTable, self->morphTable, WEDDING_DRESS_MANNEQUIN_LIMB_MAX);
        SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnDrsAnimationInfo, WEDDING_DRESS_MANNEQUIN_ANIM_IDLE);
        Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sEnDrsCylinderInit);
        CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sEnDrsColChkInfoInit);
        self->moonMaskModel = FUN_00203a30(&self->actor, play, OBJECT_MSMO, 0, 1);
        Actor_SetScale(&self->actor, 0.01f);
        self->actor.draw = EnDrs_Draw;
        self->actionFunc = EnDrs_Idle;
    }
}
#endif
}
