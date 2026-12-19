/* armcc 5.04 b82 matched TU. */
/* Package.cpp: the class at vtable 0x63AB4C (include/grezzo/package.h), slots 0 and 2. The game's assert strings name
 * the file. Slot 0 records Package.cpp:558, slot 2's callee FUN_005c5a30 records :529, and the two other functions that
 * record it (0x12CB44, :443; 0x12CEBC, :221 and :245) allocate from the heap at the same offset, 0x60. Nothing names
 * the class, so it stays Unk63AB4C. No zeldaret counterpart. */
#include "grezzo/package.h"
#include "source_locations.h"

void Unk63AB4C::FUN_005c5bcc(s32 a1, Unk63AB4CHeader* header, u16 id) {
    s32 i;

    count = header->count;
    entries = (void**)FUN_001df978(heap, count * sizeof(void*), LOC_Package_cpp_558);
    for (i = 0; i < count; i++) {
        entries[i] = NULL;
    }
    this->id = id;
}

void Unk63AB4C::FUN_005c5b88(s32 a1, s32 a2, s32 a3, s32 alt, s32 a5) {
    FUN_005c5a30(alt ? &unk_30 : &unk_1C, a1, a2, a3, a5);
}
