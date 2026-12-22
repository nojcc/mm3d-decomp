/* armcc 5.04 b82 matched TU. */
/* FUN_005d1148 (0x5D1148): takes the first entry off the list at +0x18 with FUN_00154fac and returns its owner (0x1C
 * bytes before its link), or NULL when the list is empty. Written from the game's code. */
#include "global.h"

typedef struct Unk5D1148 {
    /* 0x0 */ char unk_0[0x18];
    /* 0x18 */ void* head;
    /* 0x1C */ u8* first;
} Unk5D1148;

extern "C" {

void FUN_00154fac(void** list, u8* link); // 0x154FAC

void* FUN_005d1148(Unk5D1148* self) {
    void* owner;

    if (self->head == NULL) {
        return NULL;
    }
    owner = self->first - 0x1C;
    FUN_00154fac(&self->head, self->first);
    return owner;
}
}
