/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish2/z_en_fish2.c.
 * EnFish2_Init, by the init slot of the actor's profile. `this` is `self`. MM3D's: play is kept (0x39850C), the count
 * of fish is in PlayState (0x39852C), the animation plays at 1.5 (0x398648), unk_2B4 is 15 (0x398558), unk_FD0 is set
 * at the end (0x39857C), and the scale is copied through a core register (0x3986B0), so that copy is CopyF32
 * (CONTRIBUTING section 6). */
#include "game/actors/En_Fish2/z_en_fish2.h"

extern "C" {

#ifdef NON_MATCHING
// About 38 words off: the game loads the 1 for unk_89 again (0x398644), and the registers of the constants differ.
extern ColliderJntSphInit D_00675C20;
extern f32 D_00675C30[];

void EnFish2_Init(Actor* thisx, PlayState* play) {
    EnFish2* self = (EnFish2*)thisx;
    s32 i;
    s32 csId;

    self->play = play;
    Math_Vec3f_Copy(&self->unk_324, &self->actor.home.pos);
    self->unk_344 = self->play->unk_CE54;
    self->play->unk_CE54++;

    if (self->actor.params == 0) {
        ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
        ZARInfo* zarInfo = Actor_GetObjectZARInfo(&self->actor, self->play);
        FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                     (struct AnimationHeader*)FISH2_SKEL_ANIM_0013AC, self->jointTable, self->morphTable,
                     OBJECT_FB_LIMB_MAX);
        self->skelAnime.unk_3C.playSpeed = 1.5f;
        SkelAnime_SetUnk89(&self->skelAnime, 1);
        self->actor.unk_020[0] |= 8;
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
        if (self->unk_344 == 0) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_81_10)) {
                self->unk_2C0 = 1;
            }

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_81_20)) {
                self->unk_2C0 = 2;
            }

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_81_40)) {
                self->unk_2C0 = 3;
            }
        } else {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_81_80)) {
                self->unk_2C0 = 1;
            }

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_82_01)) {
                self->unk_2C0 = 2;
            }

            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_82_02)) {
                self->unk_2C0 = 3;
            }
        }
        csId = self->actor.csId;
        CopyF32(&self->unk_330, &D_00675C30[self->unk_2C0]);
        i = 0;

        // clang-format off
        while (csId != CS_ID_NONE) { self->csIdList[i] = csId; csId = CutsceneManager_GetAdditionalCsId(csId); i++; }
        // clang-format on

        Collider_InitAndSetJntSph(play, &self->collider, &self->actor, &D_00675C20, self->colliderElements);
        self->collider.elements[0].dim.modelSphere.radius = 5;
        self->collider.elements[0].dim.scale = 1.0f;
        self->collider.elements[0].dim.modelSphere.center.x = 1300;
        self->collider.elements[0].dim.modelSphere.center.y = 0;
        self->collider.elements[0].dim.modelSphere.center.z = 0;
        self->collider.elements[1].dim.modelSphere.radius = 5;
        self->collider.elements[1].dim.scale = 1.0f;
        self->collider.elements[1].dim.modelSphere.center.x = 500;
        self->collider.elements[1].dim.modelSphere.center.y = 0;
        self->collider.elements[1].dim.modelSphere.center.z = 0;
        self->actor.textId = 0x24C;
        func_80B28B5C(self);
    } else if (self->actor.params != 0) {
        self->unk_2B4 = 15;
        self->actor.draw = NULL;
        self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actionFunc = func_80B2A01C;
    }

    self->unk_FD0 = FUN_0020b054(FUN_001f1398(), play, 40, 0, ACTOR_EN_FISH2, 1);
}
#endif
}
