/* RVCT 4.1 b1049 matched TU. */
/* FUN_00149370 (0x149370): frees the data of one image of a texture that is the graphics library's own and clears its
 * pointers. A cube's six images are 0x44 bytes apart (0x10E880). Written from the game's code. */
#include "global.h"
#include "unk_6a3a94.h"
#include "z3Dgfx.h"

extern "C" {

// arg0 is the location and which of the two allocations are the library's own.
void FUN_00149370(u32 arg0, Unk149370* image) {
    switch (arg0) {
        case 0x2020000:
        case 0x2030000:
            if (image->data != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(image->location, 0x101, image->name, image->data);
            }
            break;
        case 0x1010000:
            if (image->unk_04 != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(0x10000, 0x101, image->name, image->unk_04);
            }
            break;
        case 0x1020000:
        case 0x1030000:
            if (image->data != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(image->location, 0x101, image->name, image->data);
            }
            if (image->unk_04 != NULL && D_006A3DB4 != NULL) {
                D_006A3DB4(0x10000, 0x101, image->name, image->unk_04);
            }
            break;
        case 0x2010000:
            break;
    }
    image->data = NULL;
    image->unk_04 = NULL;
    image->unk_08 = NULL;
}
}
