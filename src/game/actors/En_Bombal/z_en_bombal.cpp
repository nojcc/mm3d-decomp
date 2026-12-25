/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombal/z_en_bombal.c:
 * EnBombal_Init and EnBombal_Destroy, the init and destroy slots of the actor's profile (0x671794, actor 0x211).
 * Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - Init writes the actor through thisx and makes two models (func_003B9C2C) and one for each of the twenty effects
 *   (FUN_00203a30, from object 1's archive).
 * - Destroy frees the models (func_0048E654, and FUN_00208e4c for the effects') after the collider.
 * func_80C05B24 is static because MM3D inlines it. The action it sets, 0x56D3D0, is mm's func_80C05B3C: it adds to
 * oscillationAngle, sets velocity.y from its sine, steps scale and waits for the collider's hit with the same three
 * event flags. sEnBombalCylinderInit is placed at its address (symbols/data.csv). */
#include "game/actors/En_Bombal/z_en_bombal.h"

extern "C" {

static void func_80C05B24(EnBombal* self) {
    self->isPopped = false;
    self->actionFunc = func_80C05B3C;
}

void EnBombal_Init(Actor* thisx, PlayState* play) {
    EnBombal* self = (EnBombal*)thisx;
    s32 i;

    ActorShape_Init(&thisx->shape, 0.0f, ActorShadow_DrawCircle, 25.0f);
    thisx->colChkInfo.mass = 0;
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnBombalCylinderInit);
    thisx->attentionRangeType = ATTENTION_RANGE_6;
    thisx->colChkInfo.health = 1;
    self->scale = 0.1f;
    self->csId = thisx->csId;
    func_80C05B24(self);
    self->model = func_003B9C2C(thisx, play, 2, 1);
    self->model2 = func_003B9C2C(thisx, play, 1, 1);
    for (i = 0; i < ARRAY_COUNT(self->effectModels); i++) {
        self->effectModels[i] = FUN_00203a30(thisx, play, 1, 110, 1);
    }
}

void EnBombal_Destroy(Actor* thisx, PlayState* play) {
    EnBombal* self = (EnBombal*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->model);
    func_0048E654(&self->model2);
    for (i = 0; i < ARRAY_COUNT(self->effectModels); i++) {
        FUN_00208e4c(&self->effectModels[i]);
    }
}
}
