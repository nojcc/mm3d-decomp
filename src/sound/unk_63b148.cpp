/* RVCT 4.1 b1049 matched TU. */
/* The archive that SeqPlayerMgr reads from its file (Unk63B148 and its base Unk63B444 in include/z3Daudio.h): slots 4
 * (0x5D571C) and 5 (0x60C824), which build streams in the caller's memory. Slot 0 is not defined here, so this file
 * does not emit the vtables. No assert string names the file. Written from the game's code. */
#include "sound/archive_stream.h"

inline void* operator new(size_t, void* p) throw() {
    return p;
}

void* Unk63B444::vfunc_14(void* mem, u32 size, const char* path, s32 arg3, s32 arg4, s32 kind) {
    if (unk_190 && size >= sizeof(Unk63B148Child) + sizeof(Unk63B3D0)) {
        Unk63B148Child* file = new (mem) Unk63B148Child(path, NULL, 0, unk_191, FUN_005d5784, this);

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

Unk63B148Child* Unk63B148::vfunc_10(void* mem, u32 size, s32 arg2, s32 arg3) {
    if (!unk_190 || size < sizeof(Unk63B148Child)) {
        return NULL;
    }

    Unk63B148Child* child = new (mem) Unk63B148Child(unk_11C, arg2, arg3, FUN_005d5784, this);

    if (!child->unk_50) {
        return NULL;
    }
    return child;
}
