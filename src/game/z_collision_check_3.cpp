/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_collision_check.c.
 * CollisionCheck_SetAT in its own unit so it does not reschedule the matched functions in z_collision_check.cpp. */
#include "global.h"

extern "C" {

s32 CollisionCheck_SetAT(PlayState* play, CollisionCheckContext* colChkCtx, Collider* col) {
    s32 index;

    if (FrameAdvance_IsEnabled(play)) {
        return -1;
    }
    sATResetFuncs[col->shape](play, col);
    if ((col->actor != NULL) && (col->actor->update == NULL)) {
        return -1;
    }
    if (colChkCtx->colATCount >= ARRAY_COUNT(colChkCtx->colAT)) {
        return -1;
    }
    if (colChkCtx->sacFlags & SAC_ON) {
        return -1;
    }
    index = colChkCtx->colATCount;
    colChkCtx->colAT[index] = col;
    colChkCtx->colATCount++;
    return index;
}
}
