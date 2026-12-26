/* RVCT 4.1 b1049 matched TU. */
/* The waves that the archive's files name. FUN_005d592c (0x5D592C) loads the one of a wave sound into a pool;
 * Unk5D5F2C's method (0x5D5F2C) finds the file of a bank's first wave and checks that its waves are there; FUN_005d6054
 * (0x5D6054) gives a wave sound's wave, or NULL when its file is not in memory. Written from the game's code. */
#include "sound/archive.h"

s32 Unk5D5F2C::FUN_005d5f2c(s8* on, const void* bank, Unk63B0D4* archive, Unk63B168Lookup* lookup) {
    fileId = 0xFFFFFFFF;
    data = NULL;
    *on = 0;

    Unk180420 reader(bank);
    const Unk5D5F2CTable* table = (const Unk5D5F2CTable*)FUN_00180420(&reader);

    if (table == NULL) {
        return -2;
    }
    if (table->count == 0) {
        return 1;
    }

    const Unk5D5F2CEntry* entry = table->Get(0);

    if (entry == NULL) {
        return -2;
    }

    void* file = lookup->FUN_0060c948(entry->archiveId);

    if (file == NULL) {
        return -1;
    }

    Unk198B04Out info;

    archive->FUN_00198b04(entry->archiveId, &info);
    Set(entry->archiveId, file);
    *on = info.unk_8;
    if (info.unk_8) {
        Unk199148 waves(file, true);

        for (u32 i = 0; i < table->count; i++) {
            if (!waves.Has(entry->waveIndex)) {
                return 2;
            }
        }
    }
    return 0;
}

extern "C" {

bool FUN_005d592c(void* self, const void* file, s32 index, void* pool) {
    if (file == NULL) {
        return false;
    }

    u32 archiveId;
    u32 waveIndex;

    {
        Unk17CF94 reader(file);
        Unk1805E8Out wave;

        if (!FUN_001805e8(&reader, &wave, index, 0)) {
            return false;
        }
        archiveId = wave.archiveId;
        waveIndex = wave.waveIndex;
    }
    return FUN_0017cbe0(self, archiveId, waveIndex, pool, 8, NULL) != 0;
}

void* FUN_005d6054(const void* file, s32 index, Unk63B0D4* archive, Unk63B168Lookup* lookup) {
    Unk17CF94 reader(file);
    Unk1805E8Out wave;

    FUN_001805e8(&reader, &wave, index, 0);

    void* waves = lookup->FUN_0060c948(wave.archiveId);

    if (waves == NULL) {
        return NULL;
    }

    Unk198B04Out info;

    archive->FUN_00198b04(wave.archiveId, &info);

    Unk199148 waveReader(waves, info.unk_8);

    return FUN_00199148(&waveReader, wave.waveIndex);
}
}
