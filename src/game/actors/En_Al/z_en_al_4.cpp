/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Al/z_en_al.c.
 * EnAl_Init with MM3D's skeleton setup. */
#include "game/actors/En_Al/z_en_al.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the skeleton comes from the object's archive. 6 words off: the game copies the actor before play (0x2D9808).
void EnAl_Init(Actor* thisx, PlayState* play) {
    EnAl* self = (EnAl*)thisx;
    ZARInfo* zarInfo;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, MADAME_AROMA_LIMB_MAX);
    self->animIndex = ENAL_ANIM_NONE;
    FUN_0028f8dc(self, ENAL_ANIM_1);
    Collider_InitAndSetCylinder(play, &self->unk_310, &self->actor, &sEnAlCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sEnAlColChkInfoInit);
    Actor_SetScale(&self->actor, 0.01f);
    self->scheduleResult = 0;
    self->actionFunc = FUN_00348640;

    self->actionFunc(self, play);
}
#endif
}
