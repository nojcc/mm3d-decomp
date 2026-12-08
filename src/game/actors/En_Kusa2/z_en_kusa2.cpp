/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kusa2/z_en_kusa2.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's timer of 120 where mm's is 80.
 * func_80A5D7C4 as mm's, calling MM3D's frame-scaled FUN_001f7488 where mm calls Rand_S16Offset; its inlined
 * func_80A5D964 sets unk_290 to 45 (mm's unk_1D0 to 30). func_80A5BD94 and func_80A5D964 are static (MM3D
 * inlines them).
 */
#include "game/actors/En_Kusa2/z_en_kusa2.h"

extern "C" {

Vec3s D_80A5EAF4 = { 0, 0, 0 };
Vec3s D_80A5EAFC = { 0, 0, 0 };
Vec3s D_80A5EB04 = { 0, 0, 0 };

void func_80A5DC70(EnKusa2* self) {
    self->actionFunc = func_80A5DC98;
    self->actor.draw = func_80A5EA48;
    self->unk_28A = 120;
}
void func_80A5C718(EnKusa2UnkBssSubStruct* arg0) {
    Math_ScaledStepToS(&arg0->unk_20, arg0->unk_22, 0x4B0);

    if ((arg0->unk_1C > 0.0f) && (Rand_ZeroOne() < 0.05f)) {
        arg0->unk_1C = -arg0->unk_1C;
    }

    arg0->unk_0C.x = Math_SinS(arg0->unk_22) * arg0->unk_18;
    arg0->unk_0C.y += arg0->unk_1C;
    arg0->unk_0C.z = Math_CosS(arg0->unk_22) * arg0->unk_18;

    arg0->unk_00.x += arg0->unk_0C.x;
    arg0->unk_00.y += arg0->unk_0C.y;
    arg0->unk_00.z += arg0->unk_0C.z;
}

static void func_80A5BD94(EnKusa2* self) {
    if (self->unk_280 != NULL) {
        self->unk_280->unk_27E = 1;
    }
}

static void func_80A5D964(EnKusa2* self) {
    self->actor.draw = func_80A5E9B4;
    self->actionFunc = func_80A5D9C8;
    D_80A5EAF4.x = 0;
    D_80A5EAF4.y = 0;
    D_80A5EAF4.z = 0;
    D_80A5EAFC.x = 0;
    D_80A5EAFC.y = 0;
    D_80A5EAFC.z = 0;
    D_80A5EB04.x = 0;
    D_80A5EB04.y = 0;
    D_80A5EB04.z = 0;
    self->unk_290 = 45;
}

void func_80A5D7C4(EnKusa2* self, PlayState* play) {
    Actor* thisx = &self->actor;
    s16 sp2A;

    if (Actor_HasParent(&self->actor, play)) {
        SoundSource_PlaySfxAtFixedWorldPos(play, &thisx->world.pos, 20, NA_SE_PL_PULL_UP_PLANT);
        thisx->shape.shadowDraw = ActorShadow_DrawCircle;
        thisx->shape.shadowAlpha = 60;
        thisx->room = -1;
        func_80A5BD94(self);
        func_80A5D964(self);
        return;
    }

    if (!func_80A5BFD8(self, play)) {
        if ((self->unk_280 != NULL) && (self->unk_280->unk_27E != 0)) {
            thisx->shape.shadowDraw = ActorShadow_DrawCircle;
            if (self->unk_280 != NULL) {
                sp2A = Actor_WorldYawTowardActor(&self->unk_280->actor, thisx);
                thisx->home.rot.y = FUN_001f7488(-1500, 3000) + sp2A;
            }
            self->unk_288 = FUN_001f7488(72, 16);
            thisx->velocity.y = 8.8f;
            Actor_PlaySfx(thisx, NA_SE_EN_NUTS_WALK);
            func_80A5DC70(self);
        }

        if (thisx->xzDistToPlayer < 600.0f) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
            if (thisx->xzDistToPlayer < 400.0f) {
                FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
                if (thisx->xzDistToPlayer < 100.0f) {
                    Actor_OfferCarry(thisx, play);
                }
            }
        }
    }
}
}
