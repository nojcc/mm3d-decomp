/* armcc 5.04 b82 matched TU. */
/* FUN_00127394 (0x127394): the layout at the order and index its bytes at +4 and +5 give in the draw list at +0
 * (LayoutDrawManager_DrawQueue calls it). Written from the game's code.
 * FUN_00127338 (0x127338): starts one on a draw list, with 255 for both bytes. */
#include "global.h"

typedef struct Unk127394 {
    /* 0x0 */ LayoutDrawList* list;
    /* 0x4 */ u8 order;
    /* 0x5 */ u8 index;
} Unk127394;

extern "C" {

void* FUN_00127394(Unk127394* self) {
    return self->list->layouts[self->order][self->index];
}

void FUN_00127338(Unk127394* self, LayoutDrawList* list) {
    self->list = list;
    self->order = 255;
    self->index = 255;
}
}
