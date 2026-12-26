/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B4A8 (include/sound/unk_63b4a8.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "sound/unk_63b4a8.h"

s32 Unk63B4A8::Base2_vfunc_10(s32 key) {
    return vfunc_10(key);
}

s32 Unk63B4A8::vfunc_10(s32 key) {
    for (s32 i = 0; i < 9; i++) {
        if (pairs[i].key == key) {
            return pairs[i].value;
        }
    }
    return 0;
}

void Unk63B4A8::vfunc_08() {
    for (s32 i = 0; i < 9; i++) {
        pairs[i].key = -1;
        pairs[i].value = 0;
    }
}

s32 Unk63B4A8::Base2_vfunc_08(s32 key, s32 value) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (pairs[i].key == key) {
            s32 old = pairs[i].value;

            pairs[i].value = value;
            return old;
        }
    }
    for (i = 0; i < 9; i++) {
        if (pairs[i].key == -1) {
            pairs[i].key = key;
            pairs[i].value = value;
            return 0;
        }
    }
    return 0;
}
