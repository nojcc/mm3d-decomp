/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombf/z_en_bombf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnBombf_SetupAction is
 * static: MM3D inlines it. EnBombf's layout is MM3D's (the Actor is 0x1F8 bytes; Init keeps three models from
 * func_003B9C2C after unk_204).
 * EnBombf_Init, the init slot of the actor's profile (0x6718B4, actor 0x27): the timer is 210 (mm's 140, for 30 frames
 * a second), gravity is set before timer and unk_1FE and unk_204 before unk_1FC, and MM3D adds the models, bit 3 of the
 * byte at actor+0x20 and unk_1D7. Its play2 and play are mm's; play2 goes to every call that takes play whole.
 * func_808AEAB8 is static too. The action it sets, 0x4EAFAC, is mm's func_808AEAE0: the same tests of unk_204, the
 * parent, the collider's hit and the burning stick, and the same spawns. sEnBombfCylinderInit and sEnBombfJntSphInit
 * are placed at their addresses (symbols/data.csv).
 * CopyVec3f copies the position in one inline function, through core registers as the game does (CONTRIBUTING
 * section 6). */
#include "game/actors/En_Bombf/z_en_bombf.h"
#include "copy_vec3f.h"

extern "C" {

static void EnBombf_SetupAction(EnBombf* self, EnBombfActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static void func_808AEAB8(EnBombf* self, s16 arg1) {
    EnBombf_SetupAction(self, func_808AEAE0);
}

void EnBombf_Init(Actor* thisx, PlayState* play2) {
    f32 yOffset = 0.0f;
    PlayState* play = play2;
    EnBombf* self = (EnBombf*)thisx;

    Actor_SetScale(thisx, 0.01f);
    self->unk_1F8 = 1;

    Collider_InitCylinder(play2, &self->colliderCylinder);
    Collider_InitJntSph(play2, &self->colliderJntSph);
    Collider_SetCylinder(play2, &self->colliderCylinder, thisx, &sEnBombfCylinderInit);
    Collider_SetJntSph(play2, &self->colliderJntSph, thisx, &sEnBombfJntSphInit, self->colliderJntSphElements);

    if (ENBOMBF_GET(thisx) == ENBOMBF_0) {
        yOffset = 1000.0f;
    }

    ActorShape_Init(&thisx->shape, yOffset, ActorShadow_DrawCircle, 12.0f);

    CopyVec3f(&thisx->focus.pos, &thisx->world.pos);
    thisx->colChkInfo.cylRadius = 10;
    thisx->colChkInfo.cylHeight = 10;
    thisx->attentionRangeType = ATTENTION_RANGE_0;

    if (ENBOMBF_GET(thisx) == ENBOMBF_0) {
        thisx->gravity = -1.5f;
        self->timer = 210;
        self->unk_1FE = 15;
        Actor_ChangeCategory(play2, &play->actorCtx, thisx, ACTORCAT_EXPLOSIVES);
        thisx->colChkInfo.mass = 200;
        thisx->flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        EnBombf_SetupAction(self, func_808AEE3C);
    } else {
        thisx->colChkInfo.mass = MASS_IMMOVABLE;
        self->unk_204 = 1.0f;
        self->unk_1FC = 1;
        func_808AEAB8(self, ENBOMBF_GET(thisx));
    }

    thisx->cullingVolumeScale += 31000.0f;
    thisx->cullingVolumeDistance += 31000.0f;
    self->models[0] = func_003B9C2C(thisx, play2, 2, 1);
    self->models[1] = func_003B9C2C(thisx, play2, 1, 1);
    self->models[2] = func_003B9C2C(thisx, play2, 0, 1);
    thisx->unk_020[0] |= 8;
    thisx->unk_1D7 = 1;
}

void func_808AEF68(EnBombf* self, PlayState* play) {
    if (Actor_HasNoParent(&self->actor, play)) {
        EnBombf_SetupAction(self, func_808AEE3C);
        self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        func_808AEE3C(self, play);
    } else {
        self->actor.velocity.y = 0.0f;
    }
}
}
