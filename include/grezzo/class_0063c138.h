// The class whose vtable address point is 0x63C138 (header at 0x63C130). No assert string names it.
// It derives from the class at 0x63C814 and overrides only its destructor and slot 7.
#ifndef MM3D_CLASS_0063C138_H
#define MM3D_CLASS_0063C138_H

#include "grezzo/class_0063c814.h"

struct Unk63C138 : Unk63C814 {
    virtual ~Unk63C138();             // [0] 0x5FD890 (a pad row: a tail call to the base's destructor)
    virtual void vfunc_1C(void* arg); // [7] 0x5F004C
};

extern "C" {
UiAnim* FUN_00169cfc(void* layoutClass, const char* name); // 0x169CFC
extern char D_006B0AF0[];                                  // "main"
extern char D_006B0AF5[];                                  // "blink_ani"
}

#endif
