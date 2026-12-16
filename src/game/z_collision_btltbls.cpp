/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_collision_btltbls.c. Function bodies unchanged but for
 * mm's PRINTF, which MM3D does not have. sDamageTablePresets is extern: its 23 tables are not ported yet. */
#include "global.h"

extern "C" {

extern DamageTable sDamageTablePresets[23]; // 0x006683A8

DamageTable* DamageTable_Get(s32 index) {
    if ((index < 0) || (index >= ARRAY_COUNT(sDamageTablePresets))) {
        return NULL;
    }

    return &sDamageTablePresets[index];
}
}
