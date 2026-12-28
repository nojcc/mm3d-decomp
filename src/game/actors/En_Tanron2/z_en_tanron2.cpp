/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tanron2/z_en_tanron2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: mm's
 * file static D_80BB8450 (the parent Boss04) is the field boss; func_80BB6B80 is static (MM3D inlines it into
 * func_80BB7408) and zeroes speed and velocity in one chained assignment (mm's four statements).
 * EnTanron2_Destroy (0x4032C8, the destroy slot of the actor's profile) is empty in mm; MM3D's frees the 82 pairs of
 * models at +0x340 and +0x1F8 and the one at +0x4AC. */
#include "game/actors/En_Tanron2/z_en_tanron2.h"

extern "C" {

static void func_80BB6B80(EnTanron2* self) {
    self->actionFunc = func_80BB6BD8;
    self->actor.velocity.x = self->actor.velocity.y = self->actor.velocity.z = self->actor.speed = 0.0f;
    self->unk_158 = 0;
    self->unk_159 = 1;
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->collider1.dim.radius = 30;
    self->collider1.dim.height = 50;
    self->collider1.dim.yShift = -25;
}

void EnTanron2_Destroy(Actor* thisx, PlayState* play) {
    EnTanron2* self = (EnTanron2*)thisx;
    s32 i;

    for (i = 0; i < 82; i++) {
        if (self->unk_340[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), self->unk_340[i]);
            self->unk_340[i] = NULL;
        }
        if (self->unk_1F8[i] != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), self->unk_1F8[i]);
            self->unk_1F8[i] = NULL;
        }
    }
    if (self->unk_4AC != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_4AC);
        self->unk_4AC = NULL;
    }
}

void func_80BB69FC(EnTanron2* self, PlayState* play) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    Vec3f* temp_s1 = &self->boss->unk_2E4[self->actor.params];

    if (self->unk_15C == 1.0f) {
        Math_Vec3f_Copy(&self->actor.world.pos, temp_s1);
    } else {
        sp34 = Math_SmoothStepToF(&self->actor.world.pos.x, temp_s1->x, self->unk_15C, self->unk_160, 0.0f);
        sp30 = Math_SmoothStepToF(&self->actor.world.pos.y, temp_s1->y, self->unk_15C, self->unk_160, 0.0f);
        sp2C = Math_SmoothStepToF(&self->actor.world.pos.z, temp_s1->z, self->unk_15C, self->unk_160, 0.0f);

        if ((self->unk_158 == 0) && ((sp34 + sp30 + sp2C) < 2.0f)) {
            self->unk_158 = 1;
            Actor_PlaySfx(&self->actor, NA_SE_EN_B_SLIME_EAT);
        }

        Math_ApproachF(&self->unk_15C, 1.0f, 1.0f, 0.02f);
        Math_ApproachF(&self->unk_160, 20.0f, 1.0f, 1.0f);
    }

    Math_ApproachF(&self->actor.scale.x, 1.0f, 0.1f, 0.2f);
    Math_ApproachF(&self->actor.scale.y, 1.0f, 0.1f, 0.2f);
}

void func_80BB7408(EnTanron2* self, PlayState* play) {
    self->actor.world.pos.x += self->actor.velocity.x;
    self->actor.world.pos.y += self->actor.velocity.y;
    self->actor.world.pos.z += self->actor.velocity.z;
    self->actor.velocity.y -= 2.0f;

    if (self->actor.world.pos.y <= self->actor.floorHeight) {
        self->actor.world.pos.y = self->actor.floorHeight;
        if ((s8)self->actor.colChkInfo.health <= 0) {
            Actor_Kill(&self->actor);
            func_80BB71C8(self, play);
            self->boss->unk_6F6--;
            self->boss->unk_2E2 += 4;
            self->boss->unk_2E0 += 4;
        } else {
            self->actor.velocity.x *= 0.5f;
            self->actor.velocity.z *= 0.5f;
            Math_ApproachF(&self->actor.scale.x, 1.2f, 0.75f, 1.5f);
            Math_ApproachF(&self->actor.scale.y, 0.75f, 0.75f, 1.5f);
            if ((self->actor.velocity.x < 0.1f) && (self->actor.velocity.z < 0.1f)) {
                func_80BB6B80(self);
                self->unk_158 = 1;
            }
        }
    }
}
}
