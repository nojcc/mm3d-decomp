/* armcc 5.04 b82 matched TU. */
/* FUN_0017ace8 (0x17ACE8): takes an object out of the list, whose links are at the offset the list keeps. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk17ACE8Link {
    /* 0x0 */ char* next;
    /* 0x4 */ char* prev;
} Unk17ACE8Link;

typedef struct Unk17ACE8 {
    /* 0x0 */ char* head;
    /* 0x4 */ char* tail;
    /* 0x8 */ u16 count;
    /* 0xA */ u16 offset;
} Unk17ACE8;

extern "C" {

void FUN_0017ace8(Unk17ACE8* self, char* object) {
    Unk17ACE8Link* link = (Unk17ACE8Link*)(object + self->offset);

    if (link->next == NULL) {
        self->head = link->prev;
    } else {
        ((Unk17ACE8Link*)(link->next + self->offset))->prev = link->prev;
    }
    if (link->prev == NULL) {
        self->tail = link->next;
    } else {
        ((Unk17ACE8Link*)(link->prev + self->offset))->next = link->next;
    }
    link->next = NULL;
    link->prev = NULL;
    self->count--;
}
}
