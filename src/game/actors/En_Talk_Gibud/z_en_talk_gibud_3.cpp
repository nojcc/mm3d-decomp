/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Talk_Gibud/z_en_talk_gibud.c.
 * EnTalkGibud_Disappear. `this` is `self`. MM3D's: the two vectors are set from constants, where mm copies statics;
 * func_800B3030 takes an eighth argument, 11; Rand_Centered is FUN_001e8770. CopyVec3f copies the position, as the
 * game's bytes do, through core registers (CONTRIBUTING section 6). */
#include "game/actors/En_Talk_Gibud/z_en_talk_gibud.h"
#include "copy_vec3f.h"

extern "C" {

void EnTalkGibud_Disappear(EnTalkGibud* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f velocity;
    Vec3f accel;
    Vec3f pos;
    s32 numFlamesToSpawn;
    s32 i;

    Vec3f_Set(&velocity, 0.0f, 0.0f, 0.0f);
    Vec3f_Set(&accel, 0.0f, 0.6f, 0.0f);

    if (self->disappearanceTimer > 0) {
        numFlamesToSpawn = CLAMP_MAX(self->disappearanceTimer, 3);
        for (i = 0; i < numFlamesToSpawn; i++) {
            CopyVec3f(&pos, &self->actor.world.pos);
            pos.x += FUN_001e8770() * 20.0f;
            pos.y += 50.0f + (FUN_001e8770() * 50.0f);
            pos.z += FUN_001e8770() * 20.0f;
            velocity.x += FUN_001e8770() * 1.5f;
            velocity.z += FUN_001e8770() * 1.5f;
            func_800B3030(play, &pos, &velocity, &accel, 100, 0, 1, 11);
        }
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_COMMON_EXTINCT_LEV);
        player->stateFlags1 |= PLAYER_STATE1_20000000;
        self->disappearanceTimer--;
    } else {
        if (self->switchFlag != SWITCH_FLAG_NONE) {
            Flags_SetSwitch(play, self->switchFlag);
        }
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        player->stateFlags1 &= ~PLAYER_STATE1_20000000;
        Actor_Kill(&self->actor);
    }
}
}
