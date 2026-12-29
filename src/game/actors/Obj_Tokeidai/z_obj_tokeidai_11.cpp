/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_TowerClock_Init, with ObjTokeidai_SetupTowerOpening inlined. `this` is `self`. MM3D's: four model numbers
 * are set first (0x347B64 to 0x347B80), FUN_0036cb04 tests the day (0x347BE0), and home.pos is copied through core
 * registers (0x347C70 to 0x347C84), as CopyVec3f does. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off: the order of the first two stores (0x347B64), and of the loads and stores before home.pos (0x347C4C).
static void ObjTokeidai_SetupTowerOpening(ObjTokeidai* self) {
    self->actionFunc = ObjTokeidai_TowerOpening_Start;
    self->clockFaceAngularVelocity = 0;
    self->clockFaceRotationTimer = 0;
    self->yTranslation = 0;
    self->xRotation = 0;
    self->clockFaceZTranslation = 0;
}

void ObjTokeidai_TowerClock_Init(ObjTokeidai* self, PlayState* play) {
    self->actor.draw = FUN_004fe400;
    self->modelIndices[0] = 5;
    self->modelIndices[1] = 3;
    self->modelIndices[2] = 8;
    self->modelIndices[3] = 4;
    FUN_00318230(self);

    if (((play->sceneNum == SCENE_CLOCKTOWER) && (gCommonData.sceneLayer == 2) && (play->csCtx.scriptIndex == 0)) ||
        ((play->sceneNum == SCENE_00KEIKOKU) && (gCommonData.sceneLayer == 2) && (play->csCtx.scriptIndex == 0))) {
        ObjTokeidai_SetupTowerOpening(self);
    } else if (FUN_0036cb04(play)) {
        self->actor.world.pos.y += (self->actor.scale.y * 5191.0f) - 50.0f;
        self->actor.world.pos.x += Math_SinS(self->actor.world.rot.y) * self->actor.scale.z * 1791.0f;
        self->actor.world.pos.z += -Math_CosS(self->actor.world.rot.y) * self->actor.scale.z * 1791.0f;

        self->clockFaceZTranslation = -0x140;
        self->actor.shape.rot.x = -0x4000;

        CopyVec3f(&self->actor.home.pos, &self->actor.world.pos);
        self->actor.home.pos.y -= 1178.0f;
        self->actor.home.pos.z += 13.0f;

        self->actionFunc = ObjTokeidai_TowerClock_OpenedIdle;
    } else {
        self->actionFunc = FUN_002865f0;
    }
}
#endif
}
