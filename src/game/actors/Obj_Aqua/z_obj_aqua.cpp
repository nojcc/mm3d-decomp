/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Aqua/z_obj_aqua.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's fade and turn are mm's 3.25 and 1000 a frame scaled by 2/3 for
 * 30 frames a second, and once the counter runs out it waits in an action of its own, FUN_00381e14, for the player to
 * leave the states 0x300006C0 of stateFlags1 before it removes the water.
 * ObjAqua_Destroy (destroy slot of the profile at 0x689D78) destroys the cylinder as mm's does, and MM3D's also
 * frees the model at +0x25C, six pairs of models at +0x260 and +0x278 and the models of the first five elements from
 * +0x29C (FUN_001ee4b4), and the object at +0x290 (FUN_0020b8b8), 0x3B1748 to 0x3B1810. */
#include "game/actors/Obj_Aqua/z_obj_aqua.h"

extern "C" {

void FUN_00381e14(ObjAqua* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & 0x300006C0)) {
        Actor_Kill(&self->actor);
    }
}

void func_80ACBDFC(ObjAqua* self, PlayState* play) {
    s32 pad;
    f32 temp = self->counter;

    self->alpha = (s32)(temp * (3.25f * 2 / 3)) + 10;
    self->actor.shape.shadowAlpha = self->alpha;
    self->unk_198 += 667;
    if (AQUA_GET_TYPE(&self->actor) == AQUA_TYPE_HOT) {
        f32 temp_f2 = self->actor.scale.x * 10000.0f;

        EffectSsBubble_Spawn(play, &self->actor.world.pos, temp_f2 * -0.5f, temp_f2, temp_f2,
                             (Rand_ZeroOne() * 0.1f) + 0.03f);
    }
    if (self->counter <= 0) {
        self->actionFunc = FUN_00381e14;
        FUN_00381e14(self, play);
    }
}

void ObjAqua_Destroy(Actor* thisx, PlayState* play) {
    ObjAqua* self = (ObjAqua*)thisx;
    s32 i;

    Collider_DestroyCylinder(play, &self->collider);
    if (self->unk_25C != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->unk_25C);
        self->unk_25C = NULL;
    }
    for (i = 0; i < 6; i++) {
        if (self->unk_260[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), self->unk_260[i]);
            self->unk_260[i] = NULL;
        }
        if (self->unk_278[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), self->unk_278[i]);
            self->unk_278[i] = NULL;
        }
    }
    for (i = 0; i < 5; i++) {
        if (self->unk_29C[i].model != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), self->unk_29C[i].model);
            self->unk_29C[i].model = NULL;
        }
    }
    if (self->unk_290 != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_290);
        self->unk_290 = NULL;
    }
}
}
