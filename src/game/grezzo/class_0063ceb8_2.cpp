/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CEB8 (include/grezzo/class_0063ceb8.h): FUN_006036b0 (0x6036B0), which takes a picture and
 * finds its texture. It calls FUN_0060379c out of line (0x603728), so it is in a unit of its own. No assert string
 * names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063cc14.h"
#include "grezzo/class_0063ceb8.h"

// 0x6036B0. arg3 is not read. The texture is what the source gives for the picture's index, taken as none when the
// halfword at +4 is not 0 (0x603710-0x603718); the address of its texture is then taken all the same (0x60371C).
extern "C" void FUN_006036b0(Unk63CEB8* self, const Unk63CEB8Picture* picture, Unk6036B0Source* source, s32 arg3) {
    if (self->unk_0C) {
        self->texture = NULL;
        self->unk_0C = 0;
    }

    self->picture = *picture;
    self->texture = NULL;
    if (picture->textureIndex != 0xFFFF && source != NULL) {
        Unk6036B0Texture* texture = source->vfunc_04(0, picture->textureIndex);

        if (texture != NULL && texture->unk_4 != 0) {
            texture = NULL;
        }
        self->texture = texture->texture;
    }
    FUN_0060379c(self);
    self->unk_0C = 1;
}
