// An intrusive list whose items keep their link at an offset the list knows. Written from the game's code.
#ifndef MM3D_UNK_151D04_H
#define MM3D_UNK_151D04_H

#include "global.h"

typedef struct Unk151D04List {
    /* 0x0 */ void* head;
    /* 0x4 */ char unk_4[0x6];
    /* 0xA */ u16 linkOffset; // where an item's link sits; the link's next pointer is at +0x4
} Unk151D04List;

extern "C" void* FUN_00151d04(Unk151D04List* list, void* item); // 0x151D04: the item after this one, or the first

#endif
