/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c: func_808844E0, entry
 * 8 of the table at 0x679338, as in mm's D_8088911C. `this` is `self`; func_8087C1C0 is inlined. MM3D's:
 * - Animation_Change is FUN_0046bf8c and Animation_GetLastFrame FUN_00240c08, with animation 20 where mm has
 *   object_horse_link_child_Anim_00D4E8 (0x3DAC08, 0x3DAC20);
 * - while the animation plays, func_8087C1C0's running sound also plays on frames 10 and 20 (0x3DAC48 to 0x3DAC80);
 * - func_8087C1C0 plays its sounds at world.pos (0x3DAC98, 0x3DACAC), mm's at projectedPos. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void func_808844E0(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)20, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)20), ANIMMODE_ONCE, 0.0f);
        func_8087C1C0(self);
    } else if (FUN_0022dc60(&self->skelAnime, 10.0f, 2.0f / 3.0f) ||
               FUN_0022dc60(&self->skelAnime, 20.0f, 2.0f / 3.0f)) {
        func_8087C1C0(self);
    }
}
}
