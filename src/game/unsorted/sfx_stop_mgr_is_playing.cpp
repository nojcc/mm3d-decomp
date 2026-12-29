/* armcc 5.04 b82. */
/* Whether one of the sounds SfxStopMgr keeps has an id (FUN_001c08d4), at a position too (FUN_001c07e4), or two of them
 * do (FUN_001c09ac). All three are NON_MATCHING: 4, 5 and 3 words off, the registers of an entry and its position.
 * Written from the game's code. */
#include "z3Daudio.h"
#include "global.h"

#ifdef NON_MATCHING
// The id of the sound an entry holds, -1 for none.
static inline s32 GetSoundId(const Unk1C0280* entry) {
    OcarinaMgrUnk00Owner* sound = static_cast<OcarinaMgrUnk00Owner*>(entry->sound);

    return sound != NULL ? sound->id : -1;
}

bool SfxStopMgr::FUN_001c07e4(Vec3f* pos, s32 sfxId) {
    u32 bits = activeEntries;

    if (pos == NULL) {
        pos = &unk_1B2C;
    }
    for (s32 i = 0; i < 24; i++) {
        if (bits != 0) {
            Unk1C0280* entry = &entries[i];
            if (entry->pos != NULL && entry->pos == pos) {
                s32 id = GetSoundId(entry);
                if (FUN_001cd3c0(&SfxPlayMgr::Get(), id) && id == sfxId) {
                    return true;
                }
            }
            bits >>= 1;
        }
    }
    return false;
}

bool SfxStopMgr::FUN_001c08d4(Vec3f* pos, s32 sfxId) {
    u32 bits = activeEntries;

    for (s32 i = 0; i < 24; i++) {
        if (bits != 0) {
            if (entries[i].pos != NULL) {
                s32 id = GetSoundId(&entries[i]);
                if (FUN_001cd398(&SfxPlayMgr::Get(), id) && id == sfxId) {
                    return true;
                }
            }
            bits >>= 1;
        }
    }
    return false;
}

bool SfxStopMgr::FUN_001c09ac(Vec3f* pos, s32 sfxId) {
    u32 bits = activeEntries;
    bool found = false;

    if (pos == NULL) {
        pos = &unk_1B2C;
    }
    for (s32 i = 0; i < 24; i++) {
        if (bits != 0) {
            if (entries[i].pos != NULL && entries[i].pos == pos) {
                s32 id = GetSoundId(&entries[i]);
                if (FUN_001cd3ac(&SfxPlayMgr::Get(), id) && id == sfxId) {
                    if (found) {
                        return true;
                    }
                    found = true;
                }
            }
            bits >>= 1;
        }
    }
    return false;
}
#endif
