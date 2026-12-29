/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bomjimb/z_en_bomjimb.c.
 * func_80C013F0, with func_80C01C18 and func_80C012E0 inlined. mm's `this` is `self`. MM3D's: D_80C03170 is in
 * PlayState; the crate's KIBAKO_BANK_INDEX is tested; it takes the actor's rotation where mm tilts and lifts it
 * (0x3F0694); both actors' culling scale is set to 30 and distance to 1000 (0x3F06CC to 0x3F06E4); and unk_2AE is set
 * at random (0x3F06F8). CopyF32 copies a float where the game's bytes copy it through a core register (0x3F06A8 to
 * 0x3F06BC). */
#include "game/actors/En_Bomjimb/z_en_bomjimb.h"
#include "game/actors/Obj_Kibako/z_obj_kibako.h"

extern "C" {

#ifdef NON_MATCHING
static void func_80C012E0(EnBomjimb* self) {
    self->unk_2C0 = 0;
    self->unk_2AE = 0;
    self->unk_2B0 = 0;
    self->unk_2CC = 0;
    self->unk_290 = 0;
}

static void func_80C01C18(EnBomjimb* self, PlayState* play) {
    func_80C012E0(self);
    if (self->unk_2E4 != NULL) {
        if (self->unk_2E4->update != NULL) {
            self->unk_2E4->shape.rot = self->actor.world.rot;
            CopyF32(&self->unk_294.x, &self->unk_2E4->world.pos.x);
            CopyF32(&self->unk_294.y, &self->actor.world.pos.y);
            CopyF32(&self->unk_294.z, &self->unk_2E4->world.pos.z);
        }
    }
    self->actor.cullingVolumeScale = play->D_80C03170->cullingVolumeScale = 30.0f;
    self->actor.cullingVolumeDistance = play->D_80C03170->cullingVolumeDistance = 1000.0f;
    self->actor.speed = 0.0f;
    self->unk_2CA = 2;
    self->unk_2AE = FUN_001f7488(40, 60);
    self->actionFunc = FUN_00490b3c;
}

// 6 words off: the registers of the rotation's copy (0x3F0690) and of two of the position's stores (0x3F06B0,
// 0x3F06BC).
s32 func_80C013F0(EnBomjimb* self, PlayState* play) {
    Actor* sp1C;

    if (self->collider.base.ocFlags1 & OC1_HIT) {
        sp1C = self->collider.base.oc;

        if ((sp1C->id == ACTOR_OBJ_KIBAKO) && (play->D_80C03170 == NULL) && (sp1C->update != NULL) &&
            KIBAKO_BANK_INDEX(sp1C) && !Actor_HasParent(sp1C, play)) {
            play->D_80C03170 = sp1C;
            self->unk_2E4 = sp1C;
            func_80C01C18(self, play);
            return true;
        }
    }
    return false;
}
#endif
}
