/* armcc 5.04 b82 matched TU. */
/* OcarinaScreen_Draw (0x5A763C): draws its layouts: the first always, then the one its byte picks. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

typedef struct Unk5A763C {
    char unk_00[0xC];
    UiLayout* unk_0C;
    UiLayout* unk_10;
    UiLayout* unk_14;
    UiLayout* unk_18;
    char unk_1C[0x24];
    u8 unk_40;
} Unk5A763C;

extern "C" {

void OcarinaScreen_Draw(Unk5A763C* self) {
    if (self->unk_0C != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_0C, 4, 0);
    }
    if (self->unk_40) {
        if (self->unk_10 != NULL) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_10, 5, 0);
        }
    } else {
        if (self->unk_14 != NULL) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_14, 5, 0);
        }
        if (!FUN_005f7ff8((struct Unk5F7FF8*)self->unk_14) && !FUN_005f8074((struct Unk5F8074*)self->unk_14) &&
            self->unk_18 != NULL) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->unk_18, 5, 0);
        }
    }
}
}
