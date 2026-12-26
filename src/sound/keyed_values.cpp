/* RVCT 4.1 b1049 matched TU. */
/* FUN_001bd83c (0x1BD83C): finds a key's value in one of the lists that a sound file's entries have. In its own file
 * because its callers in archive_reader.cpp keep the stack aligned for it, which RVCT does not do for a function it has
 * just compiled. No assert string names the file. Written from the game's code. */
#include "sdk/sound_archive.h"

// Values that have keys from 0 to 31: a bit for each that is there, then the values in the order of their keys.
struct Unk1BD83C {
    // Which word the key's value is in, 0 for none.
    u32 GetIndex(u32 key) const {
        bool found = false;
        u32 index = 0;

        for (u32 i = 0; i < key + 1; i++) {
            if ((1 << i) & keys) {
                index++;
                if (i == key) {
                    found = true;
                }
            }
        }
        if (!found) {
            return 0;
        }
        return index;
    }

    /* 0x0 */ u32 keys;
    /* 0x4 */ u32 values[1];
};

extern "C" {

s32 FUN_001bd83c(u32* p, u32* out, s32 key) {
    const Unk1BD83C* list = (const Unk1BD83C*)p;
    u32 index = list->GetIndex(key);

    if (index == 0) {
        return false;
    }
    *out = list->values[index - 1];
    return true;
}
}
