// The class whose vtable address point is 0x63A9EC (header at 0x63A9E4). No assert string names it. Its slots 1 and
// 2 react to events of the object it holds, which has a layout at 0x15C.
#ifndef MM3D_CLASS_0063A9EC_H
#define MM3D_CLASS_0063A9EC_H

#include "global.h"

// "main", the pane name 0x5BFCB4's pool shares too.
extern const char D_0011DBEC[];

// The message ids slot 1 shows, by its index.
extern const s32 D_00626260[];

struct Unk63A9ECOwner {
    /* 0x000 */ char unk_00[0x15C];
    /* 0x15C */ void* layout;
};

extern "C" {
s32 FUN_00146398(void* table, s32 index);             // 0x146398
s32 FUN_001463ac(void* table, s32 index);             // 0x1463AC
s32 FUN_0014640c(void* table, s32 index);             // 0x14640C
void FUN_00135690(MessageMgr* msgMgr, s32 value);     // 0x135690
void FUN_0012a1e0(Unk63A9ECOwner* owner, s32 textId); // 0x12A1E0: reads the owner's layout
}

struct Unk63A9EC {
    void vfunc_04(s32 index,
                  s32 show);  // [1] 0x5C379C: hands three values for index to the message manager, then a text
    void vfunc_08(s32 event); // [2] 0x5C3840: on event 13 plays the layout's "close" on its "main" player

    /* 0x00 */ void* vtable;
    /* 0x04 */ Unk63A9ECOwner* owner;
};

#endif
