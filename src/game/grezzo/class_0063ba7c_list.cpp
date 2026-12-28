/* FUN_00156568 (0x156568): when ptr is not NULL, allocates an 8-byte node through FUN_001ccdb4's allocator, stores kind
 * 2 and ptr in it and pushes it onto the list at +0xF0 of FUN_001d6f7c's object (Unk1D6F7C) through 0x137CF8. The
 * code at 0x109874 calls it for the object's pointers it clears. FUN_001251b0 (0x1251B0) does the same with the list at
 * +0x110. Written from the game's code: no zeldaret counterpart.
 * FUN_00131d00 (0x131D00) and FUN_00140bc4 (0x140BC4) do the same with the lists at +0x130 and +0x150. */
#include "grezzo/class_0063ba7c.h"

extern "C" void FUN_00156568(Unk1D6F7C* self, void* ptr) {
    if (ptr != NULL) {
        Unk156568Node* node = (Unk156568Node*)FUN_001ccdb4()->Alloc(sizeof(Unk156568Node));

        node->kind = 2;
        node->ptr = ptr;
        FUN_00137cf8(&self->list, &node);
    }
}

extern "C" void FUN_001251b0(Unk1D6F7C* self, void* ptr) {
    if (ptr != NULL) {
        Unk156568Node* node = (Unk156568Node*)FUN_001ccdb4()->Alloc(sizeof(Unk156568Node));

        node->kind = 2;
        node->ptr = ptr;
        FUN_00137cf8(&self->unk_110, &node);
    }
}

extern "C" void FUN_00131d00(Unk1D6F7C* self, void* ptr) {
    if (ptr != NULL) {
        Unk156568Node* node = (Unk156568Node*)FUN_001ccdb4()->Alloc(sizeof(Unk156568Node));

        node->kind = 2;
        node->ptr = ptr;
        FUN_00137cf8(&self->unk_130, &node);
    }
}

extern "C" void FUN_00140bc4(Unk1D6F7C* self, void* ptr) {
    if (ptr != NULL) {
        Unk156568Node* node = (Unk156568Node*)FUN_001ccdb4()->Alloc(sizeof(Unk156568Node));

        node->kind = 2;
        node->ptr = ptr;
        FUN_00137cf8(&self->unk_150, &node);
    }
}
