/* armcc 5.04 b82 matched TU. */
/* The pool at vtable 0x63B6C0 (include/grezzo/class_0063b6c0.h): slots 0 and 1. Slot 2 (0x60EC6C) shares its
 * functions.csv row with the free list's count, which follows it. No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b6c0.h"

Unk63B5E0* Unk63B6C0::Create(Unk1B5E04* voice) {
    void* block = freeList.Pop();

    if (block != NULL) {
        Unk63B5E0* obj = FUN_005d8da4(block);

        if (obj != NULL) {
            obj->voice = voice;
            obj->unk_134 = unk_04;
        }
        return obj;
    }
    return NULL;
}

#ifdef NON_MATCHING
// 5 words off. It matches with the block given back in a method of the free list that nothing shows the game
// has, which is steering (CONTRIBUTING section 6).
void Unk63B6C0::Destroy(Unk63B5E0* obj) {
    obj->voice = NULL;
    if (obj != NULL) {
        obj->~Unk63B5E0();
        freeList.Push(obj);
    }
}
#endif
