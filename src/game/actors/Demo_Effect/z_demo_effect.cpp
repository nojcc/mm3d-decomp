/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Effect/z_demo_effect.c.
 * DemoEffect_ShrinkLight. `this` is `self`. The scale step is 0.02 at 30 frames a second.
 * DemoEffect_Destroy is named by the destroy slot of the actor's profile (0x6688E4). Its types 0-3 call
 * FUN_004d196c on the model at +0x1F8 where mm calls SkelCurve_Destroy, and MM3D adds the light types, which free
 * the model at +0x200. FUN_0047471c is mm's DemoEffect_Update by the profile's update slot. */
#include "game/actors/Demo_Effect/z_demo_effect.h"

extern "C" {

void DemoEffect_ShrinkLight(DemoEffect* self, PlayState* play) {
    Actor_SetScale(&self->actor, self->actor.scale.x - 0.02f * 2.0f / 3.0f);

    self->timer++;
    if (self->actor.scale.x < 0.02f) {
        Actor_Kill(&self->actor);
    }
}

void DemoEffect_Destroy(Actor* thisx, PlayState* play) {
    DemoEffect* self = (DemoEffect*)thisx;

    switch (DEMO_EFFECT_GET_TYPE(&self->actor)) {
        case DEMO_EFFECT_TIMEWARP_TIMEBLOCK_LARGE:
        case DEMO_EFFECT_TIMEWARP_TIMEBLOCK_SMALL:
        case DEMO_EFFECT_TIMEWARP_LIGHTBLOCK_LARGE:
        case DEMO_EFFECT_TIMEWARP_LIGHTBLOCK_VERY_LARGE:
            FUN_004d196c(self, &self->unk_1F8, NULL);
            break;

        case DEMO_EFFECT_TYPE_LIGHT_DARK_YELLOW:
        case DEMO_EFFECT_TYPE_LIGHT_PINK:
        case DEMO_EFFECT_TYPE_LIGHT_GREEN:
        case DEMO_EFFECT_TYPE_LIGHT_BLUE:
        case DEMO_EFFECT_TYPE_LIGHT_YELLOW:
            FUN_0020b8b8(FUN_001f1398(), self->unk_200);
            self->unk_200 = NULL;
            break;

        default:
            break;
    }
}

void FUN_0047471c(Actor* thisx, PlayState* play) {
    DemoEffect* self = (DemoEffect*)thisx;

    self->actionFunc(self, play);
}
}
