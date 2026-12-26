/* RVCT 4.1 b1049 matched TU. */
/* The sound archive that is in memory (Unk63B204 in include/sound/archive.h): slots 2 (0x60BA04), 4 (0x5D1D34) and 5
 * (0x60B8D4). Slot 0 is not defined here, so this file does not emit the vtable. No assert string names the file.
 * Written from the game's code. */
#include "sound/archive.h"

inline void* operator new(size_t, void* p) throw() {
    return p;
}

// The file itself, or else the one with its id in one of the groups that are in the archive.
void* Unk63B204::vfunc_08(u32 fileId) {
    Unk1802A0Out file;

    if (FUN_001802a0(fileId, &file)) {
        return GetFile(file);
    }

    u32 groupCount = FUN_0060ce48();

    for (u32 i = 0; i < groupCount; i++) {
        Unk60B6D8Out group;

        if (FUN_0060b6d8(i | 0x06000000, &group)) {
            Unk1802A0Out groupFile;

            if (FUN_001802a0(group.fileId, &groupFile)) {
                Unk18048C reader(GetFile(groupFile));
                u32 count = reader.table->count;

                for (u32 j = 0; j < count; j++) {
                    Unk18048CResult entry;

                    if (FUN_0018048c(&reader, &entry, j)) {
                        if (entry.id == fileId) {
                            void* found = entry.data;

                            if (found != NULL) {
                                return found;
                            }
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

void* Unk63B204::vfunc_10(void* mem, u32 size, u32 offset, u32 length) {
    if (data == NULL) {
        return NULL;
    }
    if (size < sizeof(Unk63B1A4)) {
        return NULL;
    }
    return new (mem) Unk63B1A4(data + offset, length);
}

void* Unk63B204::vfunc_14(void* mem, u32 size, const char* path, s32 arg3, s32 arg4, s32 kind) {
    if (size >= sizeof(Unk63B148Child) + sizeof(Unk63B3D0)) {
        Unk63B148Child* file = new (mem) Unk63B148Child(path, NULL, 0, unk_174, FUN_005d1e08, this);

        if (!file->unk_50) {
            return NULL;
        }

        bool isSet = false;

        switch (kind) {
            case 0:
                isSet = file->FUN_005d4af8(-16);
                break;
            case 1:
                isSet = file->FUN_005d4af8(-8);
                break;
            case 2:
                isSet = file->FUN_005d4af8(8);
                break;
        }
        if (isSet) {
            Unk63B3D0* stream = new ((u8*)mem + sizeof(Unk63B148Child)) Unk63B3D0(file);

            if (stream != NULL && arg3 != 0 && arg4 != 0) {
                FUN_005d54f0(stream, arg3, arg4);
            }
            return stream;
        }
    }
    return NULL;
}
