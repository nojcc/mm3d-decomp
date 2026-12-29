/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Icicle/z_bg_icicle.c.
 * FUN_003c3e8c, mm's BgIcicle_Init. `this` is `self`. MM3D's: the model comes from FUN_001f4fec (0x3C3EE4) and the
 * collision from FUN_00334434 (0x3C3EB8), the collider is set up after the params are read, in both branches (0x3C3F30,
 * 0x3C3F68), and the stalactite's yShift is 20 (0x3C3F24). */
#include "game/actors/Bg_Icicle/z_bg_icicle.h"

extern "C" {

#ifdef NON_MATCHING
// About 21 words off: the game stores unk_160 with two conditional stores (0x3C3F84), and has the play state and the
// two values from params in other registers (0x3C3E90).
static ColliderCylinderInit sCylinderInit = {
    { 0x0A, 0x11, 0x09, 0x00, 0x20, 0x01 },
    { 0x00, { 0xF7CFFFFF, 0x00, 0x04 }, { 0xF7CFFFFF, 0x00, 0x00 }, 0x01, 0x01, 0x00 },
    { 13.0f, 120.0f, 0.0f, { 0.0f, 0.0f, 0.0f } },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeScale, 1500, ICHAIN_CONTINUE),
    ICHAIN_F32(gravity, -3, ICHAIN_CONTINUE),
    ICHAIN_F32(terminalVelocity, -30, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_STOP),
};

void FUN_003c3e8c(Actor* thisx, PlayState* play) {
    BgIcicle* self = (BgIcicle*)thisx;
    s32 paramsHigh;
    s32 paramsMid;

    Actor_ProcessInitChain(thisx, sInitChain);
    DynaPolyActor_Init(&self->dyna, 0);
    DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(thisx, play, 0));
    FUN_001f4fec(thisx, play, &self->model, 0, NULL);

    paramsHigh = (thisx->params >> 8) & 0xFF;
    paramsMid = (thisx->params >> 2) & 0x3F;
    self->unk_161 = (thisx->params >> 8) & 0xFF;
    thisx->params &= 3;

    if (thisx->params == ICICLE_STALAGMITE_RANDOM_DROP || thisx->params == ICICLE_STALAGMITE_FIXED_DROP) {
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sCylinderInit);
        Collider_UpdateCylinder(thisx, &self->collider);
        self->unk_160 = ((thisx->params == ICICLE_STALAGMITE_RANDOM_DROP) ? paramsHigh : paramsMid);
        self->actionFunc = FUN_0056d108;
    } else {
        sCylinderInit.dim.yShift = 20.0f;
        Collider_InitAndSetCylinder(play, &self->collider, thisx, &sCylinderInit);
        Collider_UpdateCylinder(thisx, &self->collider);
        self->dyna.actor.shape.rot.x = -0x8000;
        self->dyna.actor.shape.yOffset = 1200.0f;
        self->actionFunc = FUN_002faf1c;
    }
}
#endif
}
