/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.c.
 * BgDblueWaterfall_Init, by its place in the actor's profile (0x65CA74), with func_80B84568 inlined. `this` is `self`.
 * MM3D's: unk_274 comes from params (0x4E0E24 to 0x4E0E54), and it makes two models, the first with a looping material
 * animation (0x4E0E58 to 0x4E0ECC), in place of mm's texture animation. It compares the floor's height with the
 * water's (0x4E0F28), where mm compares the water's with the floor's. */
#include "game/actors/Bg_Dblue_Waterfall/z_bg_dblue_waterfall.h"

extern "C" {

static void func_80B84568(BgDblueWaterfall* self, PlayState* play) {
    CollisionPoly* poly;
    WaterBox* waterBox;
    s32 bgId;
    f32 floorHeight = BgCheck_EntityRaycastFloor5(&play->colCtx, &poly, &bgId, &self->actor, &self->actor.world.pos);
    f32 waterSurface;

    if (BgCheck_GetWaterSurfaceNoBgId(play, &play->colCtx, self->actor.world.pos.x, self->actor.world.pos.z,
                                      &waterSurface, &waterBox)) {
        if (floorHeight > waterSurface) {
            self->unk_260 = floorHeight;
        } else {
            self->unk_260 = waterSurface;
        }
    } else {
        self->unk_260 = floorHeight;
    }
}

void BgDblueWaterfall_Init(Actor* thisx, PlayState* play) {
    BgDblueWaterfall* self = (BgDblueWaterfall*)thisx;
    ZARInfo* zarInfo;
    f32 scale;
    CmabResource* anim;

    Actor_ProcessInitChain(&self->actor, D_0065CAD8);
    self->actor.shape.rot.z = 0;
    self->actor.world.rot.z = 0;

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &D_0065CAA0);
    Collider_UpdateCylinder(&self->actor, &self->collider);

    self->unk_274 = 1.0f;
    scale = (u16)self->actor.params >> 9;
    if (scale != 0.0f) {
        self->unk_274 = scale * 0.01f;
    }

    zarInfo = (ZARInfo*)FUN_0048e800(&self->actor, play);
    self->unk_1F8 = (Model*)func_003B9C2C(&self->actor, play, 0x12, 1);
    self->unk_1FC = (Model*)func_003B9C2C(&self->actor, play, 4, 0);
    anim = FUN_001f269c(zarInfo, 2);
    self->unk_1F8->materialAnim->SetAnim(anim);
    self->unk_1F8->materialAnim->SetLoop(1);

    Actor_SetFocus(&self->actor, -100.0f);

    func_80B84568(self, play);
    func_80B8484C(self, play);
}
}
