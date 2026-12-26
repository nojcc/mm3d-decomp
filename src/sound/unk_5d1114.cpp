/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d1114 (0x5D1114; include/sound/unk_63b344.h): puts an entry last in the list for its kind. Written from the
 * game's code. */
#include "sound/unk_63b344.h"

extern "C" {

void FUN_005d1114(Unk5D1114* owner, Unk5D1114Entry* entry) {
    LinkList* list;

    if (entry->kind == 2) {
        list = &owner->unk_18;
        list->PushBack(&entry->link);
    } else {
        list = &owner->unk_24;
        list->PushBack(&entry->link);
    }
}
}
