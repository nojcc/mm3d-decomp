/* RVCT 4.1 b1049 matched TU. */
/* The sound thread's object (include/sound/unk_1b5c30.h). FUN_0019474c (0x19474C) puts an entry last in its list at
 * +0x1D0, in its critical section; FUN_001d0f1c (0x1D0F1C) takes one out of its list at +0x1DC. Written from the game's
 * code. */
#include "sound/unk_1b5c30.h"
#include "grezzo/os_scoped_lock.h"

extern "C" {

void FUN_0019474c(Unk1B5C30* self, Unk19474C* entry) {
    OsScopedLock lock(&self->lock);

    self->unk_1D0.PushBack(entry);
}

void FUN_001d0f1c(Unk1B5C30* self, Unk1D0F1C* entry) {
    LinkList* list = &self->unk_1DC.list;

    list->Remove(&entry->node);
}
}
