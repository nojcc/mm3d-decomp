/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Lightblock/z_obj_lightblock.c.
 * ObjLightblock_Wait. `this` is `self`. A light arrow and the cutscene both take 12 hits, mm's 8, and
 * CutsceneManager_Queue's second argument is 1. ObjLightblock_SetupPlayCutscene is static: MM3D inlines it.
 * FUN_004a95e4 (mm's ObjLightblock_Destroy) also frees MM3D's model (0x4A960C). */
#include "game/actors/Obj_Lightblock/z_obj_lightblock.h"

extern "C" {

#ifdef NON_MATCHING
// 7 words off, two short: armcc predicates and merges the two counter stores (0x582D80 to 0x582D94), and one register
// differs at 0x582D6C.
static void ObjLightblock_SetupPlayCutscene(ObjLightblock* self) {
    self->actionFunc = ObjLightblock_PlayCutscene;
}

void ObjLightblock_Wait(ObjLightblock* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        // light arrows
        if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & (1 << 13)) {
            self->collisionCounter = 12;
        }
        // light ray
        else {
            self->collisionCounter++;
        }
    } else {
        self->collisionCounter = 0;
    }

    if (self->collisionCounter >= 12) {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        ObjLightblock_SetupPlayCutscene(self);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
#endif

void FUN_004a95e4(Actor* thisx, PlayState* play) {
    ObjLightblock* self = (ObjLightblock*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}

// 0x4CEB78, mm's ObjLightblock_Update by the update slot of the actor's profile (0x68B4D0).
void FUN_004ceb78(Actor* thisx, PlayState* play) {
    ObjLightblock* self = (ObjLightblock*)thisx;

    self->actionFunc(self, play);
}
}
