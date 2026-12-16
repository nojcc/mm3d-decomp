/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_bgcheck.c: BgCheck_GetWaterSurfaceNoBgIdAlt and BgCheck_GetWaterSurfaceNoBgId, in mm's order. Function
 * bodies unchanged; the first inlines the second, as in the game. Neither matches: the game's frame is push {lr} and
 * sub sp, #8 (12 bytes, not 8-aligned), where armcc pads it to sub sp, #12. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING

s32 BgCheck_GetWaterSurfaceNoBgIdAlt(PlayState* play, CollisionContext* colCtx, f32 x, f32 z, f32* outWaterSurface,
                                     WaterBox** outWaterBox) {
    return BgCheck_GetWaterSurfaceNoBgId(play, colCtx, x, z, outWaterSurface, outWaterBox);
}

s32 BgCheck_GetWaterSurfaceNoBgId(PlayState* play, CollisionContext* colCtx, f32 x, f32 z, f32* outWaterSurface,
                                  WaterBox** outWaterBox) {
    s32 bgId;

    return BgCheck_GetWaterSurface(play, colCtx, x, z, outWaterSurface, outWaterBox, &bgId);
}
#endif
}
