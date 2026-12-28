/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_skelanime.c.
 * AnimTaskQueue_AddInterp (0x2290E8) takes the skeleton and reads its limbCount, where mm takes the count, does not
 * test the task for NULL (FUN_00232168 returns NULL when the list is full), and fills it through FUN_00229128, which
 * gives the task its base as destination too. Its own unit, so that armcc does not inline FUN_00229128. */
#include "global.h"
#include "unk_229128.h"

extern "C" {

void AnimTaskQueue_AddInterp(PlayState* play, SkelAnime* skelAnime, SkelJoint* base, SkelJoint* mod, f32 weight) {
    AnimTask* task = FUN_00232168(play->animTaskQueue, skelAnime);

    FUN_00229128(task, skelAnime->limbCount, base, mod, weight);
}
}
