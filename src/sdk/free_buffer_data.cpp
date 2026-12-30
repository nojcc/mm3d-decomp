/* RVCT 4.1 b1049 matched TU. */
/* FUN_0015c86c (0x15C86C): frees the data of a buffer object that is the graphics library's own and clears both
 * pointers. Written from the game's code. */
#include "global.h"
#include "unk_6a3dd0.h"
#include "z3Dgfx.h"

extern "C" {

void FUN_0015c86c(Unk148234Binding* binding) {
    Unk148234Buffer* buffer = binding->buffer;

    switch (buffer->unk_18) {
        case 0x2020000:
        case 0x2030000:
            if (buffer->data != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(buffer->location, 0x102, binding->name, buffer->data);
            }
            break;
        case 0x1010000:
            if (buffer->unk_04 != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(0x10000, 0x102, binding->name, buffer->unk_04);
            }
            break;
        case 0x1020000:
        case 0x1030000:
            if (buffer->data != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(buffer->location, 0x102, binding->name, buffer->data);
            }
            if (buffer->unk_04 != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(0x10000, 0x102, binding->name, buffer->unk_04);
            }
            break;
        case 0x2010000:
            break;
    }
    buffer->data = NULL;
    buffer->unk_04 = NULL;
}
}
