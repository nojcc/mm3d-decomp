/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Grasshopper/z_en_grasshopper.c.
 * FUN_002c6898 (0x2C6898) is MM3D's: EnGrasshopper_Fall sets it once the dragonfly has landed, with 60 at +0x14CC
 * (0x2C23C0 to 0x2C23E8), where mm's bursts and kills the actor there. The loop is mm's from that function, run when 30
 * frames are left (0x2C68B8), always at the floor's height (0x2C6914); func_800B3030 takes one more argument, 11
 * (0x2C6944). Below 30 frames the alpha of the material's constant colour 4 falls with the count (0x2C6978 to
 * 0x2C69C8), and nothing is dropped at the end (0x2C69EC). CopyF32 copies a float where the game's bytes copy it
 * through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Grasshopper/z_en_grasshopper.h"

extern "C" {

void FUN_002c6898(EnGrasshopper* self, PlayState* play) {
    self->unk_14CC--;
    if (self->unk_14CC == 30) {
        Vec3f firePos;
        Vec3f sFireVelocityAndAccel[] = {
            { 1.0f, 0.0f, 0.5f },   { 1.0f, 0.0f, -0.5f },  { -1.0f, 0.0f, 0.5f },
            { -1.0f, 0.0f, -0.5f }, { 0.5f, 0.0f, 1.0f },   { -0.5f, 0.0f, 1.0f },
            { 0.5f, 0.0f, -1.0f },  { -0.5f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f },
        };
        s32 i;

        for (i = 0; i < ARRAY_COUNT(sFireVelocityAndAccel); i++) {
            Math_Vec3f_Copy(&firePos, &self->actor.world.pos);
            firePos.x += Rand_CenteredFloat(30.0f);
            CopyF32(&firePos.y, &self->actor.floorHeight);
            firePos.z += Rand_CenteredFloat(30.0f);
            func_800B3030(play, &firePos, &sFireVelocityAndAccel[i], &sFireVelocityAndAccel[i], 100, 0, 2, 11);
        }

        FUN_004b4e44(play, &self->actor.world.pos, 10, NA_SE_EN_COMMON_EXTINCT_LEV);
    }

    if (self->unk_14CC < 30) {
        FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
        FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, self->unk_14CC / 30.0f);
    }

    if (self->unk_14CC == 0) {
        Actor_Kill(&self->actor);
    }
}
}
