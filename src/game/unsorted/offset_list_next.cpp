/* armcc 5.04 b82 matched TU. */
/* FUN_00151d04 (0x151D04): steps an intrusive list whose items keep their link at a per-list offset (the halfword at
 * +0xA): the head for a NULL item, else the next pointer at +0x4 of the item's link (callers 0x121D18, 0x1623C4 and
 * 0x16241C walk it). Written from the game's code: no zeldaret counterpart. No assert string names the file, so the
 * name is a placeholder. */
#include "global.h"

typedef struct Unk151D04List {
    /* 0x0 */ void* head;
    /* 0x4 */ char unk_4[0x6];
    /* 0xA */ u16 linkOffset; // where an item's link sits; the link's next pointer is at +0x4
} Unk151D04List;

extern "C" void* FUN_00151d04(Unk151D04List* list, void* item) {
    if (item == NULL) {
        return list->head;
    }
    return *(void**)((u8*)item + list->linkOffset + 4);
}
