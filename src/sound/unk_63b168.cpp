/* RVCT 4.1 b1049 matched TU. */
/* What keeps the sound files that are in memory (Unk63B168 in include/grezzo/class_0063b168.h): slot 2 (0x5D1680), and
 * its second base's FUN_0060c948 (0x60C948). Slot 0 is not defined here, so this file does not emit the vtable. No
 * assert string names the file. Written from the game's code. */
#include "grezzo/class_0063b168.h"

// Forgets the files from lo to hi, then the waves from lo to hi of each archive that loads its waves one by one.
void Unk63B168::vfunc_08(u32 lo, u32 hi) {
    if (table != NULL) {
        for (u32 i = 0; i < table->count; i++) {
            u32 file = (u32)table->entries[i];

            if (lo <= file && file <= hi) {
                table->entries[i] = NULL;
            }
        }
    }

    Unk63B0D4* archive = source;

    if (archive == NULL) {
        return;
    }

    u32 count = archive->FUN_0060cf3c();

    for (u32 i = 0; i < count; i++) {
        Unk198B04Out info;

        if (archive->FUN_00198b04(i | 0x05000000, &info) && info.unk_8) {
            void* file = vfunc_10(info.fileId);

            if (file != NULL) {
                Unk199148 waves(file, true);

                for (u32 j = 0; j < info.waveCount; j++) {
                    u32 wave = (u32)FUN_00199148(&waves, j);

                    if (wave != 0 && lo <= wave && wave <= hi) {
                        FUN_001945e4(&waves, j, NULL);
                    }
                }
            }
        }
    }
}

void* Unk63B168Lookup::FUN_0060c948(u32 id) {
    if (source == NULL) {
        return NULL;
    }

    void* file = NULL;
    u32 fileId;

    switch (id >> 24) {
        case 1: {
            Unk180248Out info;

            source->FUN_00180248(id, &info);
            fileId = info.fileId;
            break;
        }
        case 3: {
            Unk1801F0Out info;

            source->FUN_001801f0(id, &info);
            fileId = info.fileId;
            break;
        }
        case 5: {
            Unk198B04Out info;

            source->FUN_00198b04(id, &info);
            fileId = info.fileId;
            break;
        }
        case 6: {
            Unk60B6D8Out info;

            source->FUN_0060b6d8(id, &info);
            fileId = info.fileId;
            break;
        }
        default:
            return NULL;
    }
    if (fileId != 0xFFFFFFFF) {
        file = Lookup_vfunc_10(fileId);
    }
    return file;
}
