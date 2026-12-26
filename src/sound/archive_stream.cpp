/* RVCT 4.1 b1049 matched TU. */
/* The stream over a part of a file (Unk63B148Child in include/sound/archive_stream.h): slots 9 (0x5D4B78), 14
 * (0x5D4D18), 16 (0x5D4CB4) and 21 (0x60BB68). Slot 0 is not defined here, so this file does not emit the vtable. No
 * assert string names the file. Written from the game's code. */
#include "sound/archive_stream.h"

inline s32 Unk5D4B78Handle::ReadOrFail(void* buffer, u32 size) {
    s32 bytesRead;
    SdkResult result = Read(&bytesRead, buffer, size);

    Sdk_ThrowIfFailed(result, __current_pc());
    return bytesRead;
}

inline bool Unk5D4B78File::Seek(s64 offset, s32 base) {
    if (unk_1C) {
        unk_18 = SdkResult(file.Seek(offset, base));
        return !unk_18.IsFailure();
    }

    SdkResult result = file.Seek(offset, base);

    Sdk_ThrowIfFailed(result, __current_pc());
    return true;
}

inline bool Unk5D4B78File::Read(s32* bytesRead, void* buffer, u32 size) {
    if (unk_1C) {
        unk_18 = SdkResult(file.Read(bytesRead, buffer, size));
        return !unk_18.IsFailure();
    }
    *bytesRead = file.ReadOrFail(buffer, size);
    return true;
}

s32 Unk63B148Child::vfunc_24(void* buffer, u32 count) {
    if (start + size < stream.pos + count) {
        count = (start + size - stream.pos + 31) & ~31;
    }
    if (!file->Seek(stream.pos)) {
        Report(file->unk_18.value);
        return -1;
    }

    s32 bytesRead = 0;

    if (!file->Read(&bytesRead, buffer, count)) {
        Report(file->unk_18.value);
        return -1;
    }
    if (bytesRead > 0) {
        stream.FUN_005d0ec4(bytesRead);
    }
    return bytesRead;
}

void Unk63B148Child::vfunc_38() {
    if (unk_51 && unk_50) {
        Unk5D4B78File* file = this->file;

        if (file->file.handle & ~1) {
            if (file->file.handle & 1) {
                FUN_001622ec();
            }
            FUN_001515dc((void*)(file->file.handle & ~1));
            file->file.handle = 0;
        }
        unk_50 = 0;
    }
}

void Unk63B148Child::vfunc_40(s32 offset, s32 whence) {
    s32 pos;

    switch (whence) {
        case 0:
            pos = start + offset;
            break;
        case 1:
            pos = stream.pos + offset;
            break;
        case 2:
            pos = start + size - offset;
            break;
        default:
            return;
    }
    if (pos < start) {
        pos = start;
    } else if (pos > start + size) {
        pos = start + size;
    }
    stream.FUN_005d0e64(pos, 0);
}

s32 Unk63B148Child::vfunc_54() {
    return stream.pos - start;
}
