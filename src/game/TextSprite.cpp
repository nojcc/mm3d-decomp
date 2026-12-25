/* armcc 5.04 b82 matched TU. */
/* FUN_0016929c (0x16929C): copies a text element: its glyphs, into room for as many as the other has, and its layout.
 * The game's assert string names the file. Written from the game's code. */
#include "global.h"
#include "source_locations.h"
#include "z3Dlayout.h"

extern "C" {

void FUN_0016929c(TextElement* self, const TextElement* other) {
    u16 room = other->glyphRoom;

    if (self->glyphRoom != room) {
        if (self->glyphs != NULL) {
            FUN_001dace8(self->heap, self->glyphs);
            self->glyphs = NULL;
        }
        self->glyphRoom = room;
        self->glyphCount = 0;
        self->glyphs = (TextGlyph*)FUN_001df978(self->heap, room * sizeof(TextGlyph), LOC_TextSprite_cpp_368);
    }
    memcpy(self->glyphs, other->glyphs, other->glyphCount * sizeof(TextGlyph));
    self->glyphCount = other->glyphCount;
    self->unk_308 = other->unk_308;
    self->style = other->style;
    self->print = other->print;
    self->offset = other->offset;
    self->box = other->box;
}
}
