// The class whose vtable address point is 0x63D570 (header at 0x63D568): a stretch of another list's message elements.
// Slot 1 (0x613518) asks the source for its entry at first + index. A second vtable pointer at +4 (0x63D58C) is for a
// base not declared here. The destructors (slots 2 and 3) are 0: --vfe removed them. No assert string names it.
#ifndef MM3D_CLASS_0063D570_H
#define MM3D_CLASS_0063D570_H

#include "grezzo/message_element_list.h"

struct Unk63D570 : Unk63D224List {
    virtual ~Unk63D570();              // [2] and [3] 0
    virtual s32 vfunc_00();            // [0] 0x613510: count
    virtual void* vfunc_04(s32 index); // [1] 0x613518: the source's entry at first + index

    /* 0x04 */ void* vtable2; // the second base's, 0x63D58C
    /* 0x08 */ Unk63D224List* source;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 first;
    /* 0x14 */ s32 count;
};

#endif
