/* armcc 5.04 b82 matched TU. */
/* FUN_00199900: bits 1-8 of the halfword at +0x1C of the object its owner points to at +0x4 (0 when there is none);
 * TextElement_AddGlyph calls it twice, so the object is likely the font. Written from the game's code; no assert
 * string names the file. */
#include "global.h"

struct Unk199900Font {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u16 unk_1C;
};

struct Unk199900 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk199900Font* font;
};

extern "C" u32 FUN_00199900(Unk199900* self) {
    if (self->font == NULL) {
        return 0;
    }
    return (self->font->unk_1C >> 1) & 0xFF;
}
