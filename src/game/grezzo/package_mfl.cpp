/* armcc 5.04 b82 NON_MATCHING. */
/* Unk63AB4C::FUN_0012cb44 (0x12CB44), of Package.cpp, which the location record of its allocation names (line 443):
 * makes an object for each of the package's "mfl" files and reads the files into them. Written from the game's code:
 * the second search works from the archive's own address (0x12CBE4), the first from the package's. */
#include "grezzo/class_0063aa4c.h"
#include "grezzo/package.h"
#include "source_locations.h"
#include <new>

#ifdef NON_MATCHING
// About 70 words off.
void Unk63AB4C::FUN_0012cb44() {
    s32 count = 0;
    s32 fileCount = -1;
    s32 typeIndex = unk_1C.FindType(D_0013bfcc);

    if (typeIndex >= 0) {
        count = unk_1C.fileTypes[typeIndex].numFiles;
    }
    unk_50 = count;
    unk_54 = (Unk63AA3C*)FUN_001df978(heap, count * sizeof(Unk63AA3C), LOC_Package_cpp_443);

    Unk63AB4CSub* sub = &unk_1C;
    Unk63AA4C loader;

    typeIndex = sub->FindType(D_0013bfcc);
    if (typeIndex >= 0) {
        fileCount = sub->fileTypes[typeIndex].numFiles;
    }
    for (s32 i = 0; i < fileCount; i++) {
        unk_78 = i;
        new (&unk_54[i]) Unk63AA3C();

        const u32* files = (const u32*)(sub->buf + sub->fileTypes[typeIndex].filesListOffset);
        u32 file = files[i];

        loader.FUN_00150ac0(sub->buf + sub->fileOffsets[file], sub->fileInfos[file].size, unk_04);
    }
}
#endif
