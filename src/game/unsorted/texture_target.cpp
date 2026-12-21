/* FUN_00610040 (0x610040): the GL texture target for the type byte at +0x2 of the info its object points to first:
 * GL_TEXTURE_2D for 1, 3 and 4, GL_TEXTURE_CUBE_MAP for 2, else 0 (callers 0x5E4638 and 0x5EA3C8). Written from
 * the game's code: no zeldaret counterpart. */
#include "global.h"

#define GL_TEXTURE_2D 0x0DE1
#define GL_TEXTURE_CUBE_MAP 0x8513

struct Unk610040Info {
    /* 0x0 */ char unk_0[0x2];
    /* 0x2 */ u8 type;
};

struct Unk610040 {
    /* 0x0 */ Unk610040Info* info;
};

extern "C" u32 FUN_00610040(Unk610040* self) {
    switch (self->info->type) {
        case 1:
            return GL_TEXTURE_2D;
        case 2:
            return GL_TEXTURE_CUBE_MAP;
        case 3:
        case 4:
            return GL_TEXTURE_2D;
        default:
            return 0;
    }
}
