// A message visitor with the printer's slots (vtable 0x63D7FC; include/z3Dmessage.h) that counts the code points
// of the text it is given. MessagePrinter's unk_64 (0x60777C) builds one on the stack and walks elements with it.
// The printer is declared as a C struct with its vtable, so this one is too. No assert string names it, so the name
// is a placeholder (docs/grezzo_classes.md).
#ifndef MM3D_CLASS_0063D7FC_H
#define MM3D_CLASS_0063D7FC_H

#include "global.h"
#include "grezzo/unk_encoding.h"

typedef struct Unk63D7FC {
    /* 0x0 */ const MessagePrinterVtbl* vtable;
    /* 0x4 */ u32 count;
    /* 0x8 */ u8 stop;
} Unk63D7FC; // size = 0xC

extern "C" {
void FUN_006094e0(Unk63D7FC* self, const UnkEncodedString* text); // 0x6094E0, slot 0
}

#endif
