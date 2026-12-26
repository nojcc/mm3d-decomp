/* RVCT 4.1 b1049. */
/* A sequence's voice (Unk1B5E04 in include/sound/voice.h): its step (0x5D9F08), which waits for its files, starts with
 * them and then steps the sequence. Written from the game's code. */
#include "sound/loader.h"
#include "sound/sequence_file.h"
#include "sound/unk_63b344.h"
#include "sound/voice.h"

extern "C" {
void FUN_001cc680(Unk63B520* track, const char* data, u32 offset); // 0x1CC680: where it reads from
void FUN_001cc690(Unk63B520* track);                               // 0x1CC690: starts it
void FUN_001cbfa4(Unk5D5420* bank, const void* file);              // 0x1CBFA4
void FUN_001cc048(Unk5D5E84* waves, const void* file, s8 on);      // 0x1CC048
}

// What a sequence's voice starts with, once it is in memory.
struct Unk5D9F08Loaded {
    Unk5D9F08Loaded() : sequence(NULL), offset(0) {
        for (s32 i = 0; i < 4; i++) {
            banks[i] = NULL;
            waves[i] = NULL;
            on[i] = 0;
        }
    }

    /* 0x00 */ const void* sequence;
    /* 0x04 */ const void* banks[4];
    /* 0x14 */ const void* waves[4];
    /* 0x24 */ s8 on[4];
    /* 0x28 */ u32 offset; // where it starts in the sequence
};

inline bool Unk1B5E04::Alloc() {
    if (pool == NULL) {
        return false;
    }

    Unk63B640* item = pool->Alloc();

    if (item == NULL) {
        return false;
    }
    task = item;
    state = 2;
    item->Start(files);
    return true;
}

inline bool Unk1B5E04::Load() {
    Unk63B640* item = task;

    if (item->entry == NULL) {
        Unk5D1114Entry* entry = FUN_005d1148(item->files.owner);

        item->entry = entry;
        if (entry == NULL) {
            return false;
        }
        FUN_005d4540(entry);
    }
    switch (item->unk_14) {
        case 0:
            FUN_001d0a6c(Unk19405C::FUN_0019405c(), item, 1);
            return false;
        case 3:
        case 4:
            break;
        default:
            return false;
    }
    return true;
}

inline void Unk1B5E04::SetFiles(const Unk5D9F08Loaded& loaded) {
    if (unk_0C) {
        FUN_001ccca8();
    }

    Unk63B520* track = tracks[0];

    if (track == NULL) {
        vfunc_0C();
        return;
    }

    {
        Unk1CC0F0 reader;

        FUN_001cc680(track, FUN_001cc0f0(&reader, (const Unk1CC0F0File*)loaded.sequence)->data, loaded.offset);
    }
    FUN_001cc690(track);
    for (u32 i = 0; i < 4; i++) {
        const void* bank = loaded.banks[i];

        FUN_001cbfa4(&unk_134[i], bank);
        FUN_001cc048(&unk_F4[i], loaded.waves[i], loaded.on[i]);
    }
    state = 3;
    unk_0C = 1;
    FUN_001ccd78(FUN_001ccd24(), this);
    unk_166 = 1;
}

inline void Unk1B5E04::SetFiles(const Unk63B640* from) {
    Unk5D9F08Loaded loaded;

    loaded.sequence = from->result.sequence;
    loaded.offset = start.offset;
    for (s32 i = 0; i < 4; i++) {
        loaded.banks[i] = from->result.banks[i];
        loaded.waves[i] = from->result.waves[i];
        loaded.on[i] = from->result.on[i];
    }
    SetFiles(loaded);
}

#ifdef NON_MATCHING
// 9 words off: the game multiplies the bank's index in r0, RVCT in r2; it clears the record's first word before that is
// set, and tests the last loop's index on the first pass too. It reads the reader's data with a call that the linker
// replaced with the load. In a simpler class with the same code only the register is left.
void Unk1B5E04::Entry_vfunc_08() {
    switch (state) {
        case 1:
            if (!Alloc()) {
                return;
            }
            // fallthrough
        case 2: {
            if (!Load()) {
                return;
            }

            const Unk63B640* item = task;

            if (item->ok) {
                SetFiles(item);
                Skip(start.unit, start.position);
            } else {
                unk_0F = 1;
                FUN_001ccca8();
                return;
            }
        }
        default:
            break;
    }
    if (!unk_0C) {
        return;
    }
    if (!unk_0D) {
        return;
    }
    if (unk_6C != 0 || unk_70 > 0.0f) {
        FUN_005da384();
    } else if (!unk_0E) {
        FUN_005d9c0c();
    }
    for (s32 i = 0; i < 16; i++) {
        Unk63B520* track = GetTrack(i);

        if (track != NULL) {
            track->FUN_001d6aec();
        }
    }
}
#endif
