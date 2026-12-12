/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kame/z_en_kame.c.
 * EnKame_BurstIntoFlames. `this` is `self`. The color-filter store is absent. The each-frame sound is
 * FUN_004b4e44, and the flame's last argument is 11. */
#include "game/actors/En_Kame/z_en_kame.h"

extern "C" {

// mm's SoundSource_PlaySfxEachFrameAtFixedWorldPos.
void FUN_004b4e44(PlayState* play, Vec3f* pos, s32 duration, u32 sfxId); // 0x4B4E44

void EnKame_BurstIntoFlames(EnKame* self, PlayState* play) {
    Vec3f flamePos;

    SkelAnime_Update(&self->snapperSkelAnime);
    if (self->timer > 0) {
        self->timer--;
        if (self->timer == 0) {
            FUN_004b4e44(play, &self->actor.world.pos, 21, NA_SE_EN_COMMON_EXTINCT_LEV);
        }
    } else {
        self->actor.scale.x -= 0.001f;
        if (self->actor.scale.x <= 0.0f) {
            Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x60);
            Actor_Kill(&self->actor);
        } else {
            self->actor.scale.y = self->actor.scale.x;
            self->actor.scale.z = self->actor.scale.x;
        }

        flamePos.x = Rand_CenteredFloat(40.0f) + self->actor.world.pos.x;
        flamePos.y = self->actor.world.pos.y + 15.0f;
        flamePos.z = Rand_CenteredFloat(40.0f) + self->actor.world.pos.z;
        func_800B3030(play, &flamePos, &gZeroVec3f, &gZeroVec3f, 100, 0, 2, 11);
    }
}
}
