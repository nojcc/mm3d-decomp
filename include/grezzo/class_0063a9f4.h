// The class whose vtable address point is 0x63A9F4 (header at 0x63A9EC): FUN_0010fe30 constructs one (0x110098). No
// assert string names it. Its two slots react to events of the screen that holds it.
#ifndef MM3D_CLASS_0063A9F4_H
#define MM3D_CLASS_0063A9F4_H

#include "global.h"
#include "unk_10fe30.h"

// "main", the pane name 0x5BFCB4's pool shares too.
extern const char D_0011DBEC[];

// The message ids slot 1 shows, by its index.
extern const s32 D_00626260[];

extern "C" {
s32 FUN_00146398(void* table, s32 index);         // 0x146398
s32 FUN_001463ac(void* table, s32 index);         // 0x1463AC
s32 FUN_0014640c(void* table, s32 index);         // 0x14640C
void FUN_00135690(MessageMgr* msgMgr, s32 value); // 0x135690
}

struct Unk63A9F4 {
    Unk63A9F4(Unk10FE30* owner) : owner(owner) {
    }
    virtual void vfunc_00(s32 index,
                          s32 show);  // [0] 0x5C379C: hands three values for index to the message manager, then a text
    virtual void vfunc_04(s32 event); // [1] 0x5C3840: on event 13 plays the message's "close" on its "main" player

    /* 0x04 */ Unk10FE30* owner;
}; // size = 0x8

#endif
