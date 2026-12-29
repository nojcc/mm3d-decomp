/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c.
 * EnGrasshopper_SetupFly, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. The fly action is 0.
 * EnGrasshopper_Init: MM3D sets unk_14C8 at the end (0x49D918). */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

void EnGrasshopper_SetupFly(EnGrasshopper* self) {
    EnGrasshopper_ChangeAnim(self, DRAGONFLY_ANIM_FLY);
    self->baseFlyHeight = Rand_CenteredFloat(50.0f) + self->flyingHomePos.y;
    self->action = DRAGONFLY_ACTION_FLY;
    self->actionFunc = EnGrasshopper_Fly;
}

#ifdef NON_MATCHING
// About 77 words off: the game keeps the blocks of the unrolled loop out of line (0x49D614), where armcc makes them
// conditional.
extern ColliderJntSphInit D_0067843C;
extern struct DamageTable D_0067841C;

void EnGrasshopper_Init(Actor* thisx, PlayState* play) {
    EnGrasshopper* self = (EnGrasshopper*)thisx;
    s32 i;

    self->actor.hintId = 21;
    self->actor.attentionRangeType = ATTENTION_RANGE_4;
    self->actor.colChkInfo.mass = 60;
    self->actor.colChkInfo.health = 2;

    Collider_InitAndSetJntSph(play, &self->collider, &self->actor, &D_0067843C, self->colliderElements);
    self->collider.elements[0].dim.modelSphere.radius = 1;
    self->collider.elements[0].dim.scale = 22.0f;
    self->collider.elements[1].dim.modelSphere.radius = 1;
    self->collider.elements[1].dim.scale = 16.0f;
    self->collider.elements[1].dim.modelSphere.center.x = 1000;
    self->collider.elements[0].dim.modelSphere.center.x = self->collider.elements[0].dim.modelSphere.center.y =
        self->collider.elements[0].dim.modelSphere.center.z = self->collider.elements[1].dim.modelSphere.center.y =
            self->collider.elements[1].dim.modelSphere.center.z = 0;

    self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_ACTOR;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 30.0f);
    self->actor.colChkInfo.damageTable = &D_0067841C;
    Math_Vec3f_Copy(&self->flyingHomePos, &self->actor.home.pos);
    self->action = DRAGONFLY_ACTION_FLY;
    self->index = -1;

    for (i = 0; i < ARRAY_COUNT(D_0079A7E4); i++) {
        if (!D_0079A7E4[i]) {
            self->index = i;
            D_0079A7E4[i] = true;
            break;
        }
    }

    if (self->index < 0) {
        self->index = Rand_ZeroFloat(4.99f);
    }

    ZARInfo* zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_0046bf14(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)ENGRASSHOPPER_SKEL_ANIM_FLY, self->jointTable, self->morphTable,
                 DRAGONFLY_LIMB_MAX);
    self->actor.unk_020[0] |= 8;

    self->type = DRAGONFLY_GET_TYPE(&self->actor);
    if (self->type < DRAGONFLY_TYPE_UNUSED_NORMAL) {
        self->type = DRAGONFLY_TYPE_NORMAL;
    }

    if (self->type != DRAGONFLY_TYPE_GROWS_WHEN_SPAWNED) {
        self->dragonflyScale = 0.01f;
    } else {
        self->dragonflyScale = 0.0f;
        Actor_SetScale(&self->actor, 0.0f);
        self->actor.world.rot.y = self->actor.yawTowardsPlayer;
        self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        Math_Vec3f_Copy(&self->flyingHomePos, &self->actor.world.pos);
        self->flyingHomePos.y += 90.0f;
        self->collider.elements[0].dim.modelSphere.radius = self->collider.elements[1].dim.modelSphere.radius =
            self->type;
    }

    self->baseFlyHeight = Rand_CenteredFloat(50.0f) + self->flyingHomePos.y;
    EnGrasshopper_SetupFly(self);
    self->unk_14C8 = FUN_0020b054(FUN_001f1398(), play, 0x40, 1, ACTOR_EN_GRASSHOPPER, 1);
}
#endif
}
