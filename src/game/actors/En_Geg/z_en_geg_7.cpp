/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c. func_80BB16D0, with
 * `this` renamed `self`, is unchanged: every text id and its next one are mm's, and func_80BB26EC, func_80BB27D4,
 * FUN_002695e4 and FUN_00269540 call it where mm's do. */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

u16 func_80BB16D0(EnGeg* self) {
    switch (self->unk_496) {
        case 0xD5E:
            return 0xD5F;

        case 0xD5F:
            return 0xD60;

        case 0xD60:
            return 0xD61;

        case 0xD62:
            return 0xD63;

        case 0xD64:
            return 0xD65;

        case 0xD66:
            return 0xD67;

        case 0xD67:
            return 0xD68;

        case 0xD68:
            return 0xD69;

        case 0xD6A:
            return 0xD6B;

        case 0xD6B:
            return 0xD6C;

        case 0xD6C:
            return 0xD6D;

        case 0xD6E:
            return 0xD6F;

        case 0xD70:
            return 0xD71;

        case 0xD71:
            return 0xD72;

        case 0xD73:
            return 0xD74;

        case 0xD74:
            return 0xD75;

        case 0xD89:
            return 0xD8A;

        default:
            return 0;
    }
}
}
