// The class whose vtable address point is 0x63AB30 (header at 0x63AB28). No assert string names it. It is the root
// of the layout classes below: the class at 0x63C814 derives from it, and the classes at 0x63C138 to 0x63C288
// from that one. Its slot 4 (0x161AB4) stays the same in all of them. The fields up to 0x16C are its own: its
// slot 4 reads the parts and the flag at 0x164.
#include "global.h" // before the guard: global.h ends with MessageWindow, whose bases these are
#ifndef MM3D_CLASS_0063AB30_H
#define MM3D_CLASS_0063AB30_H

// The identity the layouts' code hands to a layout's slot 4: a COMDAT static of its own, apart from
// Mtx34::Identity()'s.
inline const Mtx34& UiLayout_IdentityMtx() {
    static const Mtx34 sIdentity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    return sIdentity;
}

extern "C" {
void FUN_001caaf4(void* sub);                                                  // 0x1CAAF4
void FUN_00179e7c(UiAnimPlayer* part, f32 speed);                              // 0x179E7C
void FUN_0017ffd4(UiAnimPlayer* part, UiLayout* self);                         // 0x17FFD4
void FUN_00179f00(void* sub, void* a, void* b, void* c, f32 speed, s32 extra); // 0x179F00
UiWidget* FUN_001b41e4(UiLayout* layout, s32 index);                           // 0x1B41E4: one of entries, or NULL
UiWidget* FUN_0013be58(UiWidget* root, const char* name);                      // 0x13BE58: a widget by name
UiWidget* FUN_0060ade8(UiLayout* layout, const char* name);                    // 0x60ADE8: the same from a layout
UiWidget* FUN_0060adf0(UiWidget* widget, const char* name);                    // 0x60ADF0: the search it goes on into
s32 FUN_00169e74(UiWidget* widget); // 0x169E74: the widget's kind, 1 for one that holds a layout
}

extern u8 D_0061D7E4[]; // UiLayout_Calc's second argument to slot 4

#endif
