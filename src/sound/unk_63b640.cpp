/* RVCT 4.1 b1049 matched TU. */
/* A sequence's voice and the task that loads its files (include/sound/voice.h and include/sound/unk_63b344.h):
 *   Unk5D5F2C (0x1B4F24)        the constructor of an item's id and file, the array elements of both
 *   Unk1B5E04 (0x1B5E04)        the voice's constructor (NON_MATCHING)
 *   Unk63B640::vfunc_08 (0x5D9890)  finds or loads the sequence, its banks and their waves
 * Written from the game's code. */
#include "sound/unk_63b344.h"
#include "sound/unk_63b4a8.h"
#include "sound/voice.h"
#include "grezzo/class_0063b168.h"

Unk5D5F2C::Unk5D5F2C() : fileId(0xFFFFFFFF), data(NULL) {
}

#ifdef NON_MATCHING
// 4 words off: the game stores the second base's vtable before the third's, RVCT after it.
Unk1B5E04::Unk1B5E04() : unk_78(127), unk_165(0), unk_166(0), pool(NULL), unk_178(NULL) {
    for (s32 i = 0; i < 16; i++) {
        tracks[i] = NULL;
    }
}
#endif

void Unk63B640::vfunc_08() {
    Unk63B4A8 loaded;

    loaded.FUN_005d57b4(archive);
    if (sequence.data == NULL) {
        u32 id = sequence.fileId;

        if (id != 0xFFFFFFFF) {
            if (!FUN_00155954(&loaded, id, entry, 1, 0)) {
                entry->kind = 2;
                ok = 0;
                return;
            }
            sequence.data = loaded.FUN_0060c948(id);
        }
    }

    Unk5D5F2C waves[4];
    s8 on[4] = { 0, 0, 0, 0 };

    for (u32 i = 0; i < 4; i++) {
        if (banks[i].data == NULL) {
            u32 id = banks[i].fileId;

            if (id != 0xFFFFFFFF) {
                if (!FUN_00155954(&loaded, id, entry, 4, 0)) {
                    entry->kind = 2;
                    ok = 0;
                    return;
                }
                banks[i].data = loaded.FUN_0060c948(id);
            }
        }
        if (banks[i].fileId != 0xFFFFFFFF && banks[i].data != NULL) {
            switch (waves[i].FUN_005d5f2c(&on[i], banks[i].data, archive, files)) {
                case -1:
                case 2:
                    if (!FUN_005d580c(&loaded, banks[i].data, entry)) {
                        entry->kind = 2;
                        ok = 0;
                        return;
                    }
                    waves[i].FUN_005d5f2c(&on[i], banks[i].data, archive, &loaded);
                    break;
                case 0:
                case 1:
                    break;
            }
        }
    }
    result.sequence = sequence.data;
    for (s32 i = 0; i < 4; i++) {
        result.banks[i] = banks[i].data;
        result.waves[i] = waves[i].data;
        result.on[i] = on[i];
    }
    entry->kind = 2;
    loaded.FUN_005d5b60();
    ok = 1;
}
