/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_skelanime.c.
 * FUN_0048e844 is Animation_Change by handle: the animation pointer is loaded through the handle. The game's tail
 * branch to Animation_ChangeImpl, the next function, is a NOP (armlink's --branchnop). FUN_0048e800, just before it, is
 * Actor_GetObjectZARInfo (include/z3Dplay.h) out of line. FUN_001e8010 is the archive of an object by id: its slot's
 * loaded entry (Object_GetLoadedEntry) after Object_GetSlot. Written from the game's code. */
#include "global.h"

extern "C" {

void* FUN_0048e800(Actor* actor, PlayState* play) {
    return Actor_GetObjectZARInfo(actor, play);
}

void FUN_0048e844(SkelAnime* skelAnime, struct AnimationHeader** animation, f32 playSpeed, f32 startFrame, f32 endFrame,
                  u8 mode, f32 morphFrames) {
    Animation_ChangeImpl(skelAnime, *animation, playSpeed, startFrame, endFrame, mode, morphFrames, ANIMTAPER_NONE);
}

ZARInfo* FUN_001e8010(s16 objectId, PlayState* play) {
    return &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, objectId))->zarInfo;
}
}
