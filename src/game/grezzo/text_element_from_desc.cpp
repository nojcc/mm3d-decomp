/* armcc 5.04 b82. FUN_005fdab8 is NON_MATCHING: see the comment on it. */
/* FUN_005fdab8 (0x5FDAB8), of TextSprite.cpp, which the location record of its allocation names (line 310): clears a
 * text element and makes it again from a description. Written from the game's code. The game stores some fields
 * twice, as here: the alignment (0x5FDB2C), the count and the heap (0x5FDB48, 0x5FDB50) and the style's three pointers
 * (0x5FDB6C to 0x5FDB74).
 * FUN_005fed60 (0x5FED60) clears a text element: the lines FUN_005fdab8 starts with, which armcc inlines there. It
 * stores the glyph count twice (0x5FED9C, 0x5FEDE0). */
#include "global.h"
#include "source_locations.h"
#include "grezzo/class_0063cef8.h"
#include "text_element_desc.h"

extern "C" {

void FUN_005fed60(TextElement* self) {
    if (self->glyphs != NULL) {
        FUN_001dace8(self->heap, self->glyphs);
        self->glyphs = NULL;
    }
    memset(&self->print, 0, sizeof(self->print));
    self->print.color = self->style.color;
    self->glyphCount = 0;
    self->unk_308 = 0;
    if (self->style.unk_08 != NULL) {
        FUN_00196a58(self->style.unk_08);
    }

    memset(&self->style, 0, sizeof(self->style));
    self->style.vertical = 3;
    self->style.alignment = 0;
    self->style.unk_24 = 1;
    FUN_005fe7cc(self, NULL);
    self->style.unk_F0[0] = 1;
    self->style.unk_F0[1] = 1;
    self->glyphCount = 0;
    self->glyphRoom = 0;
    self->heap = NULL;
}

#ifdef NON_MATCHING
// About 55 words off: the game copies self to a second register twice (0x5FDAE4, 0x5FDB10).
bool FUN_005fdab8(TextElement* self, const TextElementDesc* desc) {
    FUN_005fed60(self);

    self->heap = desc->heap;
    self->offset = desc->offset;
    self->box = desc->box;
    self->style.texture = NULL;
    self->style.texture2 = NULL;
    self->style.unk_08 = NULL;
    self->style.shadow = desc->shadow;
    self->style.color = desc->color;
    self->style.alignment = desc->alignment;
    self->style.vertical = desc->vertical;
    self->style.spacing = desc->spacing;
    self->style.unk_24 = desc->unk_25;
    self->style.unk_28 = desc->unk_26;
    self->style.unk_2C = desc->unk_27;
    self->style.unk_30 = D_0061EFF8;
    self->style.unk_40 = D_0061EFE8;
    FUN_005fe7cc(self, NULL);
    self->style.unk_F4 = 0.0f;
    self->style.unk_F8 = 0.0f;
    self->glyphs = (TextGlyph*)FUN_001df978(self->heap, desc->glyphRoom * sizeof(TextGlyph), LOC_TextSprite_cpp_310);
    self->glyphRoom = desc->glyphRoom;
    self->style.texture = desc->texture;
    self->style.texture2 = desc->texture2;
    return FUN_001b83b8(self, desc->messageId, -1, desc->unk_34);
}
#endif
}
