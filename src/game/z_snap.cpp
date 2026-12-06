/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_snap.c.
 * Function body as mm's but for the save, which is MM3D's CommonData (include/z3Dsave.h): its SaveData holds the
 * picture flags directly where the N64 game's has them in saveInfo. */
#include "global.h"

extern "C" {

u32 Snap_CheckFlag(s32 flag) {
    CommonData* saveCtx = &gCommonData;

    if (flag < 0x20) {
        return saveCtx->save.pictoFlags0 & (1 << flag);
    } else {
        flag &= 0x1F;
        return saveCtx->save.pictoFlags1 & (1 << flag);
    }
}
}
