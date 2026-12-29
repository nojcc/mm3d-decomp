/* armcc 5.04 b82 matched TU. */
/* Package.cpp: the class at vtable 0x63AB4C (include/grezzo/package.h), slots 0 and 2. The game's assert strings name
 * the file. Slot 0 records Package.cpp:558, slot 2's callee FUN_005c5a30 records :529, and the two other functions that
 * record it (0x12CB44, :443; 0x12CEBC, :221 and :245) allocate from the heap at the same offset, 0x60. Nothing names
 * the class, so it stays Unk63AB4C. No zeldaret counterpart.
 * FUN_005c5a30 (NON_MATCHING) makes an entry for one of an archive's files, found by its type's name. */
#include "grezzo/package.h"
#include "source_locations.h"
#include <string.h>

void Unk63AB4C::FUN_005c5bcc(s32 a1, Unk63AB4CHeader* header, u16 id) {
    s32 i;

    count = header->count;
    entries = (Unk63AB4CResource**)FUN_001df978(heap, count * sizeof(void*), LOC_Package_cpp_558);
    for (i = 0; i < count; i++) {
        entries[i] = NULL;
    }
    this->id = id;
}

#ifdef NON_MATCHING
// About 44 words off: registers, and the order of the archive's fields' loads.
void Unk63AB4C::FUN_005c5a30(Unk63AB4CSub* sub, s32 id, s32 type, s32 index, s32 arg5) {
    const char* name = typeNames->vfunc_00(type);
    s32 typeIndex = -1;

    for (u32 i = 0; i < sub->header->typeCount; i++) {
        if (strcmp(name, (const char*)sub->buf + sub->fileTypes[i].typeNameOffset) == 0) {
            typeIndex = i;
            break;
        }
    }

    const u32* files = (const u32*)(sub->buf + sub->fileTypes[typeIndex].filesListOffset);
    u32 file = files[index];
    const void* data = sub->buf + sub->fileOffsets[file];
    u32 dataSize = sub->fileInfos[file].size;

    u32 size = factory->vfunc_00(type);
    void* mem = FUN_001df978(heap, size, LOC_Package_cpp_529);
    Unk63AB4CResource* res = factory->vfunc_04(mem, size, type, 0);
    res->type = type;
    res->id = id;
    res->unk_08 = arg5;
    res->vfunc_08(data, dataSize);
    entries[id - this->id] = res;
}
#endif

void Unk63AB4C::FUN_005c5b88(s32 id, s32 type, s32 index, s32 alt, s32 arg5) {
    FUN_005c5a30(alt ? &unk_30 : &unk_1C, id, type, index, arg5);
}
