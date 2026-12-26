/* RVCT 4.1 b1049 matched TU. */
/* The task that loads a sequence's files (include/sound/unk_63b344.h): Unk63B640::vfunc_08 (0x5D9890) finds or loads
 * the sequence, its banks and their waves. Written from the game's code. */
#include "sound/unk_63b344.h"
#include "sound/unk_63b4a8.h"
#include "grezzo/class_0063b168.h"

void Unk63B640::vfunc_08() {
    Unk63B4A8 loaded;

    loaded.FUN_005d57b4(files.archive);
    if (files.sequence.data == NULL) {
        u32 id = files.sequence.fileId;

        if (id != 0xFFFFFFFF) {
            if (!FUN_00155954(&loaded, id, entry, 1, 0)) {
                entry->kind = 2;
                ok = 0;
                return;
            }
            files.sequence.data = loaded.FUN_0060c948(id);
        }
    }

    Unk5D5F2C waves[4];
    s8 on[4] = { 0, 0, 0, 0 };

    for (u32 i = 0; i < 4; i++) {
        if (files.banks[i].data == NULL) {
            u32 id = files.banks[i].fileId;

            if (id != 0xFFFFFFFF) {
                if (!FUN_00155954(&loaded, id, entry, 4, 0)) {
                    entry->kind = 2;
                    ok = 0;
                    return;
                }
                files.banks[i].data = loaded.FUN_0060c948(id);
            }
        }
        if (files.banks[i].fileId != 0xFFFFFFFF && files.banks[i].data != NULL) {
            switch (waves[i].FUN_005d5f2c(&on[i], files.banks[i].data, files.archive, files.files)) {
                case -1:
                case 2:
                    if (!FUN_005d580c(&loaded, files.banks[i].data, entry)) {
                        entry->kind = 2;
                        ok = 0;
                        return;
                    }
                    waves[i].FUN_005d5f2c(&on[i], files.banks[i].data, files.archive, &loaded);
                    break;
                case 0:
                case 1:
                    break;
            }
        }
    }
    result.sequence = files.sequence.data;
    for (s32 i = 0; i < 4; i++) {
        result.banks[i] = files.banks[i].data;
        result.waves[i] = waves[i].data;
        result.on[i] = on[i];
    }
    entry->kind = 2;
    loaded.FUN_005d5b60();
    ok = 1;
}
