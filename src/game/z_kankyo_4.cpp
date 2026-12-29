/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_kankyo.c.
 * Environment_DrawSunLensFlare is NON_MATCHING: see the comment on it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"
#include "z3Denvironment.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: FUN_0018bee4 takes more arguments than mm's Environment_DrawLensFlare. About 24 words off: the
// order in which its arguments are stored.
void Environment_DrawSunLensFlare(PlayState* play, EnvironmentContext* envCtx, View* view, struct PlayUnk100* gfxCtx,
                                  Vec3f* vec) {
    if ((play->unk_883B == 0) && !(GET_ACTIVE_CAM(play)->stateFlags & CAM_STATE_UNDERWATER) &&
        (play->skyboxId == SKYBOX_NORMAL_SKY) && (play->unk_8917[0] == 0)) {
        f32 v0 = Math_CosS(CURRENT_TIME - CLOCK_TIME(12, 0));
        Vec3f pos;

        CopyF32(&pos.x, &vec->x);
        CopyF32(&pos.y, &vec->y);
        CopyF32(&pos.z, &vec->z);
        FUN_0018bee4(play, (EnvironmentContext*)play->unk_86B0, &play->view, play->unk_0100, &pos, 370.0f, v0 * 120.0f,
                     1.0f, 1.0f, 400, true, &envCtx->unk_10C, &D_0068866C, 0xFFFCB0, 0);
    }
}
#endif
}
